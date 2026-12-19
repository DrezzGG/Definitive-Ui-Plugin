#include <mod/amlmod.h>
#include <mod/logger.h>

#include <aml-psdk/game_sa/engine/MobileMenu.h>
#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>
#include <aml-psdk/game_sa/utils/TextureUtils.h>

#include <cstdio>
#include <cstring>

MYMODCFGNAME(net.drezz.definitiveui, DefinitiveUI, 0.1.0, Drezz, net.drezz.definitiveui)

BEGIN_DEPLIST()
ADD_DEPENDENCY_VER(net.rusjj.aml, 1.2)
END_DEPLIST()

namespace
{
    // Android GTA SA external game-files directory.
    constexpr const char* kAssetRoot =
        "/storage/emulated/0/Android/data/com.rockstargames.gtasa/files/drezz/DEUI";

    RwTexture* g_background = nullptr;
    RwTexture* g_start = nullptr;
    RwTexture* g_game = nullptr;
    RwTexture* g_settings = nullptr;
    RwTexture* g_exit = nullptr;
    bool g_loadAttempted = false;
    bool g_assetsReady = false;

    bool LoadTexture(RwTexture*& out, const char* relativePath, const char* textureName)
    {
        char path[512]{};
        std::snprintf(path, sizeof(path), "%s/%s", kAssetRoot, relativePath);
        out = TextureUtils::LoadPNG(path, textureName, rwFILTERLINEAR);
        if (!out)
            logger->Print(LogP_Warn, "Texture load failed: %s", path);
        return out != nullptr;
    }

    void LoadMenuTextures()
    {
        if (g_loadAttempted)
            return;

        g_loadAttempted = true;
        const bool bg = LoadTexture(g_background, "backgrounds/MainMenu.png", "DEUI_BACKGROUND");
        const bool start = LoadTexture(g_start, "textures/MainMenu/Start.png", "DEUI_START");
        const bool game = LoadTexture(g_game, "textures/MainMenu/Game.png", "DEUI_GAME");
        const bool settings = LoadTexture(g_settings, "textures/MainMenu/Settings.png", "DEUI_SETTINGS");
        const bool exit = LoadTexture(g_exit, "textures/MainMenu/Exit.png", "DEUI_EXIT");

        g_assetsReady = bg && start && game && settings && exit;
        logger->Info("Main Menu assets: background=%d start=%d game=%d settings=%d exit=%d",
            bg, start, game, settings, exit);
    }

    void DrawTexture(RwTexture* texture, float x, float y, float width, float height)
    {
        if (!texture)
            return;

        CSprite2d sprite;
        sprite.m_pTexture = texture;
        sprite.Draw(x, y, width, height, CRGBA(255, 255, 255, 255));
        sprite.m_pTexture = nullptr;
    }

    void DrawPrototypeMenu()
    {
        LoadMenuTextures();
        if (!g_assetsReady)
            return;

        const float screenW = static_cast<float>(RsGlobal.maximumWidth);
        const float screenH = static_cast<float>(RsGlobal.maximumHeight);
        if (screenW <= 0.0f || screenH <= 0.0f)
            return;

        // Prototype layout: full-screen background and four original menu buttons.
        DrawTexture(g_background, 0.0f, 0.0f, screenW, screenH);

        const float buttonW = screenW * 0.22f;
        const float buttonH = buttonW / 4.15f;
        const float x = screenW * 0.73f;
        const float firstY = screenH * 0.49f;
        const float spacing = buttonH * 1.12f;

        DrawTexture(g_start, x, firstY, buttonW, buttonH);
        DrawTexture(g_game, x, firstY + spacing, buttonW, buttonH);
        DrawTexture(g_settings, x, firstY + spacing * 2.0f, buttonW, buttonH);
        DrawTexture(g_exit, x, firstY + spacing * 3.0f, buttonW, buttonH);
    }
}

// Render only on the actual title/main-menu screen. Pause and in-game HUD are untouched.
DECL_HOOK(void, MobileMenu__Render, MobileMenu* self)
{
    MobileMenu__Render(self);
    if (!self || !self->IsMainMenuScreen())
        return;

    DrawPrototypeMenu();
}

ON_MOD_LOAD()
{
    logger->SetTag("DefinitiveUI");
    logger->Info("Definitive UI prototype 0.1.0 loaded");
    logger->Info("External assets: %s", kAssetRoot);
    HOOK(MobileMenu__Render, MobileMenu::Render);
}

ON_MOD_UNLOAD()
{
    // AML unload is not guaranteed. Textures are intentionally kept alive for
    // the lifetime of the game to avoid destroying resources during a render.
}
