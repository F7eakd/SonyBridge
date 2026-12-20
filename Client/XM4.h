#pragma once
#include "BluetoothWrapper.h"
#include <map>
#include <algorithm>
#include <stdexcept>

// One instance per RFCOMM session, used exclusively on the bridge's serial queue.
class XM4 {
    using Values = std::map<std::string,int>;
    Values state;
    BluetoothWrapper& bt;
    bool identified = false;
    bool touch = false, multi = false;
    using Bytes = std::vector<unsigned char>;
    Bytes get(Bytes query, bool table2=false) {
        if (!identified || bt.getProtocolVersion()!=SonyProtocolVersion::V1)
            throw std::logic_error("Expected a WH-1000XM4 on protocol v1.");
        auto r=bt.sendCommandAndReadResponse(Buffer(query.begin(),query.end()),query[0]+1,query[1],
            table2 ? DATA_TYPE::DATA_MDR_NO2 : DATA_TYPE::DATA_MDR);
        return Bytes(r.begin(),r.end());
    }
    void send(Bytes data, bool table2=false) {
        if (!identified || bt.getProtocolVersion()!=SonyProtocolVersion::V1)
            throw std::logic_error("Wrong headset protocol.");
        bt.sendCommand(Buffer(data.begin(),data.end()),table2 ? DATA_TYPE::DATA_MDR_NO2 : DATA_TYPE::DATA_MDR);
    }
    bool named(unsigned char slot, std::string name) {
        auto r=get({0xd0,slot});
        return r.size()>=5+name.size() && r[2]==2 && r[3]==name.size()
            && std::equal(name.begin(),name.end(),r.begin()+4);
    }
    void read(std::string key) {
        if (key=="sensitivity" || key=="voice" || key=="timeout") {
            auto r=get({0xfa,5});
            if(r.size()==6 && r[2]==0 && r[3]<=2 && r[4]<=1 && r[5]<=3) {
                state["sensitivity"]=r[3]; state["voice"]=r[4]; state["timeout"]=r[5]; return;
            }
        } else if (key=="pressure") {
            auto r=get({0x86,1});
            if(r.size()==6 && r[5]<=12) { state[key]=r[5]; return; }
        } else if(key=="play") {
            auto r=get({0xa2,1});
            if(r.size()==4 && r[2]==0 && r[3]<=3) { state[key]=r[3]; return; }
        } else {
            Bytes r;
            int format=0, maximum=1;
            if(key=="pause") r=get({0xf6,3});
            if(key=="quality") r=get({0xe6,1});
            if(key=="touch" && touch) { r=get({0xd6,0xd1}); format=1; }
            if(key=="multi" && multi) { r=get({0xd6,0xd2}); format=1; }
            if(key=="guidance") { r=get({0x46,1,1},true); format=1; }
            if(key=="volume") { r=get({0xa6,1,0x20}); format=0x20; maximum=30; }
            if(key=="button") {
                r=get({0xf6,6}); format=1;
                if(r.size()==4 && (r[3]==0 || r[3]==0x31 || r[3]==0x32)) maximum=0x32;
                else r.clear();
            }
            if(r.size()==4 && r[2]==format && r[3]<=maximum) { state[key]=r[3]; return; }
        }
        throw std::runtime_error("Unexpected XM4 setting response.");
    }
public:
    explicit XM4(BluetoothWrapper& link): bt(link) {}
    const Values& values() const { return state; }
    void discover(const std::string& model) {
        if(model!="WH-1000XM4" || bt.getProtocolVersion()!=SonyProtocolVersion::V1) return;
        identified=true;
        try {
            auto caps=get({6,1});
            if(caps.size()>=3 && caps.size()==size_t(caps[2])+3 &&
               std::find(caps.begin()+3,caps.end(),0x21)!=caps.end()) state["power"]=1;
        } catch(...) {}
        try { touch=named(0xd1,"TOUCH_PANEL_SETTING"); } catch(...) {}
        try { multi=named(0xd2,"MULTIPOINT_SETTING"); } catch(...) {}
        for(auto key:{"pause","touch","multi","quality","button","sensitivity","pressure","volume","guidance"})
            try { read(key); } catch(...) {}
        try {
            auto cap=get({0xa0,1});
            if(cap.size()>=4 && cap[3]==1) read("play");
        } catch(...) {}
    }
    void refresh(bool full) {
        for(auto key:{"volume","play","pause","touch","multi","quality","button","sensitivity","pressure","guidance"}) {
            if(!full && std::string(key)!="volume" && std::string(key)!="play") break;
            if(state.count(key)) try { read(key); } catch(...) {}
        }
    }
    void change(const std::string& key, int value) {
        if(!state.count(key) || value<0 || value>255) throw std::invalid_argument("Unavailable setting.");
        auto v=(unsigned char)value;
        // Only reached through the explicit power-off confirmation. Never part of polling.
        if(key=="power" && v==1) { send({0x22,0,1}); return; }
        if(key=="pressure" && v<=1) { send({0x84,1,0,v}); return; }
        if(key=="play" && (v==1 || v==2 || v==3 || v==7)) { send({0xa4,1,0,v}); return; }
        if(key=="volume" && v<=30) send({0xa8,1,0x20,v});
        else if(key=="pause" && v<=1) send({0xf8,3,0,v});
        else if(key=="touch" && v<=1) send({0xd8,0xd1,1,v});
        else if(key=="multi" && v<=1) send({0xd8,0xd2,1,v});
        else if(key=="guidance" && v<=1) send({0x48,1,1,v},true);
        else if(key=="button" && (v==0 || v==0x31 || v==0x32)) send({0xf8,6,1,v});
        else if(key=="quality" && v<=1) send({0xe8,1,0,v});
        else if((key=="sensitivity" && v<=2) || (key=="timeout" && v<=3) || (key=="voice" && v<=1)) {
            read(key);
            auto settings=state;
            settings[key]=value;
            send({0xfc,5,0,(unsigned char)settings.at("sensitivity"),(unsigned char)settings.at("voice"),(unsigned char)settings.at("timeout")});
        } else throw std::invalid_argument("Invalid XM4 option.");
        read(key);
        if(state.at(key)!=value) throw std::runtime_error("The XM4 did not confirm the change. Check the connection and try again.");
    }
};
