# Hxync

A port of [cool-retro-term](https://github.com/swordfish90/cool-retro-term) to Android. Hxync keeps the CRT aesthetic — scanlines, phosphor glow, screen curvature and brings it to a real local Linux terminal on unrooted Android devices.

## `> Default Amber`

<img src="https://user-images.githubusercontent.com/121322/32070717-16708784-ba42-11e7-8572-a8fcc10d7f7d.gif" width="1000" alt="Default Amber">

## `C:\ IBM DOS`

<img src="https://user-images.githubusercontent.com/121322/32070716-16567e5c-ba42-11e7-9e64-ba96dfe9b64d.gif" width="1000" alt="Default IBM DOS">

## `$ Default Green`

<img src="https://user-images.githubusercontent.com/121322/32070715-163a1c94-ba42-11e7-80bb-41fbf10fc634.gif" width="1000" alt="Default Green">

## Status

Hxync is in ***early development***. The CI pipeline that builds the APK is being established; the terminal backend and CRT UI integration are not yet functional. There are no usable releases at this time. This README will be updated as milestones are reached.

## Description

Hxync is a terminal emulator for Android that reproduces the look and feel of cathode-ray tube displays. It is a port of [cool-retro-term](https://github.com/swordfish90/cool-retro-term), adapted for touch-first use and for Android's process model.

The terminal engine is a Qt6 QML port of Konsole's terminal widget, [qmltermwidget](https://github.com/Swordfish90/qmltermwidget), maintained in this project as a submodule.

Hxync runs a real local Linux userland on unrooted Android devices. Privileged operations are emulated through a Rust-based fake-root layer rather than `proot` or `libfakeroot.so`. This layer is under active development and is the main technical risk of the project.

## Planned Features

- Local Linux shell on unrooted Android devices
- Custom on-screen keyboard with Ctrl, Esc, Tab, arrows, and function keys
- Long-press text selection and system clipboard integration
- CRT effects with three graphics profiles: Full CRT, Lite CRT, and Performance
- Session persistence with a Termux-style foreground notification
- Pinch-to-zoom font scaling
- Theme support: built-in cool-retro-term profiles plus custom themes
- Clickable URL detection in terminal output
- Configuration at ~`/.config/hxync.conf`

## Requirements

- Android 9 (API 28) or later
- arm64-v8a, armeabi-v7a, x86_64, or x86 device
- No root required

## Install

Hxync is not yet available for installation. Once the first builds are stable, sideload APKs will be published on the [Releases](https://github.com/duskine/Hxync/releases) page.

F-Droid publication is planned after the project is stable. Because F-Droid does not accept prebuilt Qt binaries, the F-Droid recipe requires building Qt from source on their infrastructure, which will be addressed after the GitHub Releases workflow is settled.

## Building

Hxync is built entirely in CI using GitHub Actions. There is no local PC build path. The workflow installs the Android SDK and NDK, JDK 21, Rust with Android targets, and a prebuilt Qt 6 Android kit, then compiles and packages the APK.

## Requirements

- Qt 6.12 or later (Android kit)
- Android SDK with platform 36 and build-tools 36
- Android NDK 27.2.12479018 or later
-  JDK 21
- Rust stable with Android targets (for the fake-root layer)
- `cargo-ndk`

## CI

Push to `master` or trigger the workflow manually via `workflow_dispatch`. The resulting debug APK is uploaded as a build artifact named `app-debug.apk`.

## Submodules

The `qmltermwidget` submodule points to this project's fork at [duskine/Hxync-qmltermwidget](https://github.com/duskine/Hxync-qmltermwidget). Clone with submodules:

```bash
git clone --recursive https://github.com/duskine/Hxync.git
```

Or, in an existing checkout:

```bash
git submodule sync --recursive
git submodule update --init --recursive --remote
```

## Architecture

| Component | Role |
|-----------|------|
| Qt 6 QML | User interface and CRT shader effects |
| `qmltermwidget` | Terminal rendering and text buffer |
| Rust fake-root layer | Unprivileged execution of a Linux userland without `proot` |
| Kotlin `MainActivity` | Android integration: session service, notifications, intents |
| GitHub Actions | Build, cross-compile, and APK packaging |

The Vulkan graphics backend is the primary target, with OpenGL ES as a fallback. Both are provided by Qt's QRhi layer.

## Credits

Hxync is a derivative work of the following projects:

- [cool-retro-term](https://github.com/swordfish90/cool-retro-term) by Filippo Scognamiglio — the original CRT terminal emulator
- [qmltermwidget](https://github.com/Swordfish90/qmltermwidget) — the Qt QML terminal widget derived from Konsole
- [Konsole](https://invent.kde.org/utilities/konsole) — the KDE terminal emulator that qmltermwidget descends from

The original CRT shader effects, themes, and terminal behavior come from cool-retro-term and are used here under the terms of the GPL.

## License

Hxync is distributed under the ***GNU General Public License, version 2.0 or later*** (GPL-2.0-or-later), inherited from cool-retro-term and qmltermwidget. See [LICENSE](gpl-3.0.txt) for the full text.

As required by the GPL, the complete corresponding source for every distributed binary is available in this repository.
