# Pojav Control

GTA San Andreas Android AML plugin inspired by PojavLauncher's customizable keyboard controls.

## Identity
- Mod: **Pojav Control**
- Libraries: `libPojavControl32.so` and `libPojavControl64.so`
- SAUtils integration target: **Pojav Control**
- Layout path: `game/files/Custom Pojav Control/`
- Format: original PojavLauncher CustomControls JSON v8

## Version 0.2.0
- AML plugin identity and dual-ABI NDK configuration.
- Native JSON v8 parser using nlohmann/json.
- Reads button names, up to four keycodes, dynamic position strings, opacity, colors, dimensions, toggle, swipe, passthrough, and display flags.
- Validates field types, dimensions, collection sizes, and layout limits.
- Reads drawer and joystick collection counts.
- No INI configuration.

## Compatibility
Only original Pojav JSON version 8 is accepted. Legacy conversion (versions 1–7 and versionless v1) is not implemented. Dynamic position expressions are evaluated by the portable runtime. Editor data operations and JSON persistence are implemented, but the visual in-game editor, overlay rendering, and GTA SA input adapter are still pending.

## Runtime
```
game/
└── files/
    └── Custom Pojav Control/
        └── default.json
```

## Build outputs
- `armeabi-v7a/libPojavControl32.so`
- `arm64-v8a/libPojavControl64.so`
- `Custom-Pojav-Control-JSON.zip`

## Roadmap
1. JSON model and validation.
2. Pojav-style rendering and multi-touch tracking.
3. GTA SA input adapter.
4. In-game editor and layout save/load.
5. SAUtils settings integration.

## Credits
- Author: Drezz
- References: PojavLauncher, Android Mod Loader, AML PSDK
- Credits: RusJJ, ChatGPT
