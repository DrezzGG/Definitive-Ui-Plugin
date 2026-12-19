# Definitive UI Plugin

Native Android Mod Loader prototype for the GTA San Andreas main menu.

## Runtime asset directory

Place the external texture pack at:

`Android/data/com.rockstargames.gtasa/files/drezz/DEUI/`

Expected structure:

```
DEUI/
├── backgrounds/
│   └── MainMenu.png
└── textures/
    └── MainMenu/
        ├── Start.png
        ├── Game.png
        ├── Settings.png
        └── Exit.png
```

The plugin reads PNG files at runtime through RenderWare. The images are not embedded in the shared library.

## Prototype scope

- Replaces the title-screen background and draws the four extracted menu button textures.
- Uses the game's existing `MobileMenu::Render` and `IsMainMenuScreen` APIs.
- Does not hook pause-menu rendering or HUD rendering.
- This first prototype is visual only; native menu input/selection behavior remains owned by the game and visual alignment still requires an in-game check.

## Build

GitHub Actions builds both `armeabi-v7a` and `arm64-v8a` AML libraries and packages the external texture directory.

## Credits

- Author: Drezz
- Credits: RusJJ, Android Mod Loader SDK, ChatGPT
