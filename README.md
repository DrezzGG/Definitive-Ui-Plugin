# Definitive UI Plugin

Native Android Mod Loader prototype for the GTA San Andreas main menu.

## Runtime asset directory

Install the texture folder under the GTA game directory:

`game/files/drezz/DEUI/`

Expected structure:

```
game/
└── files/
    └── drezz/
        └── DEUI/
            ├── backgrounds/
            │   └── MainMenu.png
            └── textures/
                └── MainMenu/
                    ├── Start.png
                    ├── Game.png
                    ├── Settings.png
                    └── Exit.png
```

The plugin loads these PNGs at runtime from the game directory. It does not use a hard-coded `Android/data` path and does not embed the textures inside the shared library.

## Prototype scope

- Draws the extracted background and four menu button textures on the title screen.
- Uses the game's existing `MobileMenu::Render` and `IsMainMenuScreen` APIs.
- Does not hook pause-menu rendering or HUD rendering.
- Visual prototype only: native input/selection behavior remains owned by the game; exact placement requires an in-game check.

## Build

GitHub Actions builds `armeabi-v7a` and `arm64-v8a` AML libraries and packages the texture directory as `game/files/drezz/DEUI`.

## Credits

- Author: Drezz
- Credits: RusJJ, Android Mod Loader SDK, ChatGPT
