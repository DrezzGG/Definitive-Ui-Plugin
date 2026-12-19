# Pojav Control

A GTA San Andreas Android AML plugin project inspired by PojavLauncher's customizable keyboard controls.

## Project identity

- Mod name: Pojav Control
- Libraries: `libPojavControl32.so` and `libPojavControl64.so`
- Settings integration target: SAUtils
- Layout directory: `game/files/Custom Pojav Control/`
- Layout format: PojavLauncher CustomControls JSON (version 8 target)

## Pojav JSON compatibility

The native loader reads the original PojavLauncher `CustomControls` object structure:

- `version`
- `scaledAt`
- `mControlDataList`
- `mDrawerDataList`
- `mJoystickDataList`

Button data follows Pojav's `ControlData` fields, including `name`, `keycodes`, `dynamicX`, `dynamicY`, `isToggle`, `opacity`, colors, dimensions, and display flags.

This bootstrap currently validates and inspects layout JSON. It does **not yet render the touch overlay, implement the editor, or translate touch events into GTA SA input**. Those are the next development stages; the first build is intended to establish the dual-ABI AML and JSON foundation.

## Runtime directory

```
game/
└── files/
    └── Custom Pojav Control/
        └── default.json
```

No INI configuration is used.

## Build

GitHub Actions builds:
- `armeabi-v7a/libPojavControl32.so`
- `arm64-v8a/libPojavControl64.so`

It also packages the sample JSON layout.

## Credits

- Author: Drezz
- References: PojavLauncher, Android Mod Loader, AML PSDK
- Credits: RusJJ, ChatGPT
