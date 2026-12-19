# Pojav Control — Android launcher and layout editor

Standalone Android app prototype for Pojav-style control layouts and touch gestures.

## Current prototype
- Native launcher screen with a list of installed launchable apps.
- Overlay permission flow and foreground floating panel.
- Draggable overlay panel with a relative touchpad, tap, double-tap and swipe actions.
- Pojav JSON v8 import/export through Android's Storage Access Framework.
- Basic JSON v8 control editor: add a WASD + SPACE + SHIFT preset and remove controls.
- Android 8.0+ (API 26), Java 17, universal APK target.

## Important platform boundary
The Android app can export Pojav JSON v8 control definitions. Pojav's own input engine is responsible for translating those keycodes into game keyboard events when the layout is loaded by Pojav.

For other apps, an ordinary non-root Android app cannot inject arbitrary hardware keyboard events or a true system-wide HID mouse. The floating mouse prototype uses AccessibilityService touch gestures (tap/double-tap/swipe), not native mouse move/right-click events. Compatibility depends on the target app and Android version. A true 1:1 keyboard/mouse experience requires a supported integration inside the target launcher/game or a separate hardware/input bridge.

## Build
JDK 17 + Android SDK platform 35:
`gradle --no-daemon assembleDebug`

APK output:
`app/build/outputs/apk/debug/app-debug.apk`

The original AML plugin sources and JSON v8 C++ parser/runtime remain on this branch as reference material; the standalone Android app is being developed separately from the existing `main` branch.
