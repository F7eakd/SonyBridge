# SonyBridge XM4 for this Mac

Open **SonyBridge XM4** in /Applications. This is a separate, locally signed build of [SonyBridge 0.4.0](https://github.com/AmitRajput-Dev/SonyBridge/tree/v0.4.0). Quit one before using the other since both use the same Sony Bluetooth control service.

Pair the WH-1000XM4 in macOS Bluetooth settings. With the Mac connected to it, launch the app. It checks for the exact Bluetooth name WH-1000XM4 and protocol v1. The … button shows firmware and codec details. The power icon offers a choice between disconnecting the app and powering off the headphones.

The original window and menu-bar controls remain. Scroll down to Settings for playback, Speak-to-Chat, wearing detection, touch gestures, announcements, multipoint, Bluetooth priority, CUSTOM button, NC Optimizer and auto power-off. Wind reduction appears under Noise Canceling. Select Manual, Custom 1 or Custom 2 to edit that EQ slot. Changing priority or multipoint can interrupt Bluetooth. Assistant assignments need the corresponding service on a phone.

Use Sony Sound Connect for firmware, voice language packages, activity and location recognition, 360 Reality Audio setup, account features and listening history. SonyBridge reads paired device information when the headset returns it. The XM4 does not use this app's v2 playback pin commands.

## Mac preferences

Click … in the main window or use the controls below Connect headphones when disconnected. **Hide Dock icon** keeps SonyBridge accessible from the headphones icon in the menu bar. **Open at login** uses macOS Login Items. If approval is required, use the link under the switch to open System Settings.

## Verification

Read live settings and tested automatic connection, wind reduction, touch gestures, Speak-to-Chat focus, and Custom 1 recall. Restored the original settings. The power confirmation was opened and canceled. Disruptive commands including actual shutdown, calibration and multipoint switching were not tested on hardware. Run the offline checks with the command below.

## Rebuilding

Quit SonyBridge XM4, then run these commands from this folder.

    sh Client/tests/run-macos.sh
    bash build.sh

Copy the resulting build/Install/SonyBridge XM4.app to /Applications after quitting the previous version. The local build uses Command Line Tools with the macOS 26.5 SDK and the existing app's compiled storyboard and assets. It preserves the sandbox and Bluetooth entitlement, uses a separate bundle identifier, and verifies the ad hoc signature. Homebrew upgrades do not replace this copy.

Protocol references include the [XM4 contribution](https://github.com/Plutoberth/SonyHeadphonesClient/pull/103), [libmdr v1 tables](https://github.com/mos9527/SonyHeadphonesClient/tree/6d6296ad48e02d58a9d1eb65a6f546a3a8069824/libmdr/include/mdr/Generated), [Gadgetbridge](https://github.com/Freeyourgadget/Gadgetbridge) and live device capability replies. The general settings identifiers reported by this headset distinguish its touch panel from multipoint. No firmware commands are used.
