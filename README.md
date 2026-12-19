# Pojav Control

A GTA San Andreas Android AML plugin inspired by PojavLauncher's customizable on-screen keyboard controls.

## Identity

- Mod: **Pojav Control**
- Native libraries: `libPojavControl32.so` and `libPojavControl64.so`
- SAUtils tab: **Pojav Control**
- Layout directory: `game/files/Custom Pojav Control/`
- Layout format: original PojavLauncher CustomControls JSON v8
- Configuration: no INI file

## Version 0.3.0

- AML plugin bootstrap for armeabi-v7a and arm64-v8a.
- Pojav JSON v8 parsing with validation and preservation of unknown root/button fields.
- Dynamic position expression evaluation, including `dp()` and `px()`.
- RenderWare/ImGui touch overlay for imported virtual buttons.
- GLFW-to-GTA SA keyboard event adapter through the game's `LIB_InputEvent` event path.
- Hold and toggle button behavior, with up to four keycodes per button.
- In-game editor: add, clone, delete, rename, set keycode, adjust position/size/opacity, toggle state, and save/reload JSON.
- SAUtils settings tab with editor, reload, and overlay actions.
- Portable runtime tests for parsing, positioning, hold/toggle state, editor operations, and JSON persistence.
- GitHub Actions builds both native ABIs and packages the sample layout.

## Current limitations

- Only Pojav JSON version 8 is accepted; automatic conversion of legacy versions 1–7 is not implemented.
- Button rendering and the common GLFW keyboard key map are implemented. Joystick and drawer rendering/editing are not implemented yet; their JSON data is preserved when saving.
- Pojav special negative keycodes are not mapped.
- The current ImGui touch path has not been validated for simultaneous multi-touch.
- Menu-specific visibility and swipe/pass-through behavior still need further integration and device testing.

## Layout path

```
game/
└── files/
    └── Custom Pojav Control/
        └── default.json
```

## Build artifacts

- `libPojavControl32.so` — armeabi-v7a
- `libPojavControl64.so` — arm64-v8a
- `Custom-Pojav-Control-JSON.zip` — sample layout package

## Build

Open the [GitHub Actions workflow](https://github.com/DrezzGG/Definitive-Ui-Plugin/actions/workflows/build.yml) and download the latest successful `PojavControl-Android` artifact.

## Credits

- Author: Drezz
- PojavLauncher: JSON format and behavior reference
- Android Mod Loader and AML PSDK
- SAUtils
- Dear ImGui and the RenderWare ImGui backend from [gtasa-android-plugins-base](https://github.com/kudanilll/gtasa-android-plugins-base)
- RusJJ and ChatGPT
