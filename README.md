# SonyBridge XM4

[По-русски](README.ru.md)

Control **Sony WH-1000XM4** headphones from the Mac menu bar. Check the battery, switch between noise cancellation and ambient sound, or adjust the equalizer while listening.

[Download SonyBridge XM4 0.4.0 for Apple silicon](https://github.com/F7eakd/SonyBridge/releases/download/v0.4.0/SonyBridge-XM4-0.4.0-macOS-arm64.zip) · macOS 12 or later

## First connection

1. Unzip the download and move **SonyBridge XM4.app** to Applications. The app is ad hoc signed and has not been notarized by Apple. macOS may block the first launch.
2. Connect the headphones in macOS Bluetooth settings. The app looks for the exact name `WH-1000XM4`.
3. Quit any other copy of SonyBridge, open this one and allow Bluetooth access.

Open **…** for the current codec, firmware version, login and Dock settings. If you hide the Dock icon, use the headphones icon in the menu bar to reopen the window.

## Headphone settings

Choose **Manual**, **Custom 1** or **Custom 2** to edit an EQ preset. Wind reduction is under noise cancellation. Scroll down for Speak-to-Chat, touch controls, wearing detection, the CUSTOM button and automatic power-off. Changing multipoint or connection priority can briefly disconnect Bluetooth.

Use Sony Sound Connect on your phone for firmware updates and voice language packs.

## Building and testing

This is an unofficial Mac variant of [SonyBridge 0.4.0](https://github.com/AmitRajput-Dev/SonyBridge/tree/v0.4.0), distributed under the [MIT license](LICENSE). See [XM4.md](XM4.md) for protocol references and hardware test coverage.

The build script expects Xcode Command Line Tools with the macOS 26.5 SDK and an installed copy at `/Applications/SonyBridge XM4.app` for compiled artwork and storyboards. Quit the app before rebuilding.

```sh
sh Client/tests/run-macos.sh
bash build.sh
```

The result is in `build/Install/`.
