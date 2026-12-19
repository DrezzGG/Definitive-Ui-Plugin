# Pojav Control — Android control center

Standalone Android launcher and Pojav JSON v8 layout editor.

## Included in 0.3.0
- Dark control-center UI with quick launch and overlay actions.
- Pojav package launch detection plus installed-app picker.
- JSON v8 import/export using Android Storage Access Framework.
- Control list editor: create, edit, duplicate and delete controls.
- Editable keycodes (up to four), dynamic X/Y expressions, dimensions, opacity, background color, corner radius, toggle, swipeable, in-game/menu visibility and pass-through.
- Keyboard preset with WASD, SPACE, SHIFT, E/Q, ESC and number keys.
- Layout scale setting and safe preservation of imported drawer/joystick arrays.
- Floating virtual-mouse panel: draggable header, relative touchpad, left click, long-press/right-click gesture, double tap, vertical scroll and adjustable sensitivity.
- Android 8.0+ (API 26), target API 28, universal Java APK build.

## Compatibility boundary
Pojav JSON v8 is consumed by Pojav's own input engine. This app edits and exports that layout format; it does not inject arbitrary keyboard events into other applications. Android Accessibility gestures provide tap, long-press and swipe-style mouse actions, but they are not a native HID mouse and cannot guarantee true 1:1 pointer behavior. For native mouse/keyboard events, integration inside Pojav or a hardware input bridge is required.

Imported joystick and drawer JSON objects are retained during import/export. Their complete schema is not defined by the checked-in C++ parser, so the app deliberately does not generate guessed structures.

## Build
JDK 17 + Android SDK platform 35:
`gradle --no-daemon assembleDebug`

APK:
`app/build/outputs/apk/debug/app-debug.apk`


## Pojav UI and virtual-mouse reference

The Android app now reuses the PojavLauncher virtual-mouse and custom-controls vector icons and follows the upstream custom-controls editor concepts. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and [LICENSES/LGPL-3.0.txt](LICENSES/LGPL-3.0.txt) for attribution and licensing.

The touchpad panel is an Android companion overlay. It does not run inside Pojav's renderer/input loop, so Android Accessibility gestures cannot emit the same GLFW mouse events as Pojav's internal `AndroidPointerCapture` and `CallbackBridge`. Exact in-game mouse parity requires an in-launcher integration or a dedicated input bridge; the current overlay must not be described as full 1:1 mouse emulation.
