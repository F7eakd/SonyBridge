#!/bin/bash
set -eu
cd "$(dirname "$0")/Client"
export MACOSX_DEPLOYMENT_TARGET=12.0
export SDKROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk
b="$PWD/../build"
app="$b/Install/SonyBridge XM4.app"
mkdir -p "$b/Install"
name=SonyHeadphonesClient
swiftc -swift-version 5 -O -module-name "$name" -import-objc-header macos/$name-Bridging-Header.h -emit-objc-header-path "$b/$name-Swift.h" -whole-module-optimization -emit-object macos/*.swift -o "$b/ui.o"
clang++ -std=c++20 -O2 -I. -I"$b" -fobjc-arc -c macos/*.mm Headphones.cpp BluetoothWrapper.cpp ByteMagic.cpp TimedMessageQueue.cpp CommandSerializer.cpp
mv *.o "$b/"
swiftc "$b"/*.o -lc++ -framework IOBluetooth -framework IOBluetoothUI -framework Cocoa -o "$b/$name"
if [[ ! -d "$app" ]]; then ditto "/Applications/SonyBridge XM4.app" "$app"; fi
cp "$b/$name" "$app/Contents/MacOS/$name"
plutil -replace CFBundleIdentifier -string local.sonybridge.xm4 "$app/Contents/Info.plist"
plutil -replace CFBundleName -string "SonyBridge XM4" "$app/Contents/Info.plist"
codesign --force -s - --entitlements macos/$name.entitlements "$app"
codesign --verify --strict "$app"
