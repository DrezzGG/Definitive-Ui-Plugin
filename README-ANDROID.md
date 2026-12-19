# Pojav Control — Android App

Standalone Android companion app for virtual touch controls and Pojav-style layout workflows.

## Current milestone (0.1.0)
- Native Android launcher screen.
- Floating overlay panel with draggable header.
- Accessibility Service gesture bridge for taps and swipes.
- Android Storage Access Framework entry points for Pojav JSON v8 import/export (file serialization is the next implementation step).
- Android 8.0+ (API 26), Java 17 build, universal APK.

## Important input limitation
Android AccessibilityService can dispatch touch gestures after the user explicitly enables the service. It does **not** inject arbitrary hardware keyboard key events into every game. The current overlay's TAP and SWIPE controls are gesture demonstrations, not full keyboard emulation. Game-specific key injection requires a supported integration and must be tested per target app.

## Build
Run `gradle assembleDebug` with JDK 17 and Android SDK platform 35. The APK is produced at `app/build/outputs/apk/debug/app-debug.apk`.

The original AML plugin sources and Pojav JSON v8 parser remain in the repository while the Android app is developed on the `android-app` branch.
