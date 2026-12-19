#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/interface.h>
#include <plugin-sdk/renderware/imgui/imgui_impl_renderware.h>
#include <mod/thirdparty/imgui/imgui.h>
#include <isautils.h>

#include "PojavLayout.h"
#include "isautils.h"
#include "PojavRuntime.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

MYMOD(net.drezz.pojavcontrol, PojavControl, 0.3.0, Drezz)
NEEDGAME(com.rockstargames.gtasa)

BEGIN_DEPLIST()
ADD_DEPENDENCY_VER(net.rusjj.aml, 1.2)
ADD_DEPENDENCY_VER(net.rusjj.gtasa.utils, 1.4)
END_DEPLIST()

namespace
{
    constexpr const char* kLayoutPath = "game/files/Custom Pojav Control/default.json";
    using InputEventFn = void (*)(int, void*);

    struct KeyboardEventInfo
    {
        int key;
        unsigned int keyChar;
    };

    InputEventFn g_inputEvent = nullptr;
    ISAUtils* g_sautils = nullptr;
    pojav::Layout g_layout;
ISAUtils* sautils = nullptr;
bool g_controlsEnabled = true;
int g_enableSettingId = -1;

void OnEnableChanged(int, int newValue, void*)
{
    g_controlsEnabled = newValue != 0;
    logger->Info("Pojav Control: enabled setting changed to %d", g_controlsEnabled ? 1 : 0);
}

void OnReloadLayout(uintptr_t)
{
    LoadPojavLayout();
}
    bool g_overlayEnabled = true;
    bool g_editorOpen = false;
    bool g_layoutDirty = true;
    int g_selectedIndex = -1;
    int g_nameBufferIndex = -1;
    char g_nameBuffer[96] = {};
    float g_editX = 0.0f;
    float g_editY = 0.0f;
    float g_screenWidth = 0.0f;
    float g_screenHeight = 0.0f;
    std::vector<bool> g_buttonHeld;

    int GlfwToOsKey(int key)
    {
        if (key >= 65 && key <= 90)
        {
            static const int letters[26] = {
                42,59,57,44,30,45,46,47,35,48,49,50,61,60,36,37,28,31,43,32,34,58,29,56,33,55
            };
            return letters[key - 65];
        }
        if (key >= 48 && key <= 57) return 14 + key - 48;
        if (key >= 290 && key <= 301) return 1 + key - 290;

        switch (key)
        {
            case 256: return 0;
            case 257: return 53;
            case 258: return 27;
            case 259: return 26;
            case 260: return 73;
            case 261: return 74;
            case 262: return 82;
            case 263: return 81;
            case 264: return 80;
            case 265: return 79;
            case 266: return 77;
            case 267: return 78;
            case 268: return 75;
            case 269: return 76;
            case 280: return 41;
            case 284: return 71;
            case 32: return 68;
            case 39: return 52;
            case 44: return 62;
            case 45: return 24;
            case 46: return 63;
            case 47: return 64;
            case 59: return 51;
            case 61: return 25;
            case 91: return 38;
            case 92: return 40;
            case 93: return 39;
            case 96: return 13;
            case 340: return 54;
            case 341: return 66;
            case 342: return 67;
            case 344: return 65;
            case 345: return 70;
            case 346: return 69;
            default: return -1;
        }
    }

    void EmitGameKey(int glfwKey, bool down)
    {
        if (!g_inputEvent)
            return;

        const int osKey = GlfwToOsKey(glfwKey);
        if (osKey < 0)
            return;

        KeyboardEventInfo eventInfo{osKey,
            static_cast<unsigned int>(glfwKey >= 32 && glfwKey <= 126 ? glfwKey : 0)};
        g_inputEvent(down ? 1 : 2, &eventInfo);
    }

    pojav::Runtime g_runtime([](int key, bool down) { EmitGameKey(key, down); });

    uint32_t ToImGuiColor(int32_t argb, float opacity)
    {
        const uint32_t value = static_cast<uint32_t>(argb);
        const int a = static_cast<int>(((value >> 24) & 0xFF) * std::clamp(opacity, 0.0f, 1.0f));
        const int r = static_cast<int>((value >> 16) & 0xFF);
        const int g = static_cast<int>((value >> 8) & 0xFF);
        const int b = static_cast<int>(value & 0xFF);
        return IM_COL32(r, g, b, a);
    }

    void ConfigureRuntime(float width, float height)
    {
        if (!g_layoutDirty && width == g_screenWidth && height == g_screenHeight)
            return;

        g_runtime.CancelAll();
        const float density = std::clamp(height / 720.0f, 0.65f, 2.5f);
        if (!g_runtime.Configure(g_layout, width, height, density, 8.0f))
            logger->Print(LogP_Warn, "Pojav Control: one or more dynamic positions could not be evaluated");

        g_screenWidth = width;
        g_screenHeight = height;
        g_buttonHeld.assign(g_layout.buttons.size(), false);
        g_layoutDirty = false;
    }

    bool LoadPojavLayout()
    {
        g_runtime.CancelAll();
        std::string error;
        if (!pojav::LoadLayout(kLayoutPath, g_layout, error))
        {
            logger->Print(LogP_Warn, "Pojav Control: layout load failed: %s", error.c_str());
            return false;
        }

        g_selectedIndex = g_layout.buttons.empty() ? -1 : 0;
        g_nameBufferIndex = -1;
        g_layoutDirty = true;
        logger->Info("Pojav Control: Pojav JSON v%d loaded (%u buttons, %u drawers, %u joysticks)",
            g_layout.version, static_cast<unsigned>(g_layout.buttons.size()),
            static_cast<unsigned>(g_layout.drawerCount), static_cast<unsigned>(g_layout.joystickCount));
        return true;
    }

    void SavePojavLayout()
    {
        std::string error;
        if (pojav::SaveLayout(kLayoutPath, g_layout, error))
            logger->Info("Pojav Control: layout saved");
        else
            logger->Error("Pojav Control: save failed: %s", error.c_str());
    }

    void SelectButton(int index)
    {
        if (index < 0 || static_cast<std::size_t>(index) >= g_layout.buttons.size())
            return;
        g_selectedIndex = index;
        g_nameBufferIndex = -1;
        const auto& rects = g_runtime.GetButtonRects();
        if (static_cast<std::size_t>(index) < rects.size())
        {
            g_editX = rects[index].left;
            g_editY = rects[index].top;
        }
    }

    void DrawControlButtons()
    {
        if (!g_overlayEnabled)
        {
            g_runtime.CancelAll();
            std::fill(g_buttonHeld.begin(), g_buttonHeld.end(), false);
            return;
        }

        const auto& rects = g_runtime.GetButtonRects();
        for (std::size_t i = 0; i < g_layout.buttons.size() && i < rects.size(); ++i)
        {
            const auto& button = g_layout.buttons[i];
            if (!button.displayInGame)
                continue;

            const auto& rect = rects[i];
            const float width = std::max(16.0f, rect.right - rect.left);
            const float height = std::max(16.0f, rect.bottom - rect.top);
            ImGui::SetNextWindowPos(ImVec2(rect.left, rect.top), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
            ImGui::SetNextWindowBgAlpha(0.0f);

            char id[48];
            std::snprintf(id, sizeof(id), "##PojavControl_%u", static_cast<unsigned>(i));
            const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground |
                ImGuiWindowFlags_NoFocusOnAppearing;

            if (ImGui::Begin(id, nullptr, flags))
            {
                const ImVec2 p = ImGui::GetWindowPos();
                const ImVec2 size = ImGui::GetWindowSize();
                ImDrawList* draw = ImGui::GetWindowDrawList();
                const float radius = button.cornerRadius > 0.0f
                    ? std::min(width, height) * button.cornerRadius / 100.0f : 7.0f;

                draw->AddRectFilled(p, ImVec2(p.x + size.x, p.y + size.y),
                    ToImGuiColor(button.bgColor, button.opacity), radius);
                if (button.strokeColor != 0)
                    draw->AddRect(p, ImVec2(p.x + size.x, p.y + size.y),
                        ToImGuiColor(button.strokeColor, button.opacity), radius, 0, 1.2f);

                ImGui::SetCursorScreenPos(p);
                ImGui::InvisibleButton("##touch", size);
                const bool active = ImGui::IsItemActive();
                const bool clicked = ImGui::IsItemClicked();

                if (clicked && g_editorOpen)
                    SelectButton(static_cast<int>(i));

                if (!g_editorOpen)
                {
                    if (active && !g_buttonHeld[i])
                    {
                        g_runtime.PointerDown(static_cast<int>(i + 1),
                            (rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
                        g_buttonHeld[i] = true;
                    }
                    else if (!active && g_buttonHeld[i])
                    {
                        g_runtime.PointerUp(static_cast<int>(i + 1));
                        g_buttonHeld[i] = false;
                    }
                }

                const ImVec2 labelSize = ImGui::CalcTextSize(button.name.c_str());
                draw->AddText(ImVec2(p.x + (size.x - labelSize.x) * 0.5f,
                                     p.y + (size.y - labelSize.y) * 0.5f),
                    IM_COL32(255, 255, 255, 255), button.name.c_str());
            }
            ImGui::End();
        }
    }

    void DrawEditor()
    {
        const float scale = std::clamp(ImGui::GetIO().DisplaySize.y / 720.0f, 0.75f, 2.0f);
        ImGui::SetNextWindowSize(ImVec2(360.0f * scale, 420.0f * scale), ImGuiCond_FirstUseEver);
        if (!ImGui::Begin("Pojav Control Editor", &g_editorOpen))
        {
            ImGui::End();
            return;
        }

        ImGui::Text("Pojav JSON v%d", g_layout.version);
        ImGui::Text("%u buttons | %u drawers | %u joysticks",
            static_cast<unsigned>(g_layout.buttons.size()),
            static_cast<unsigned>(g_layout.drawerCount),
            static_cast<unsigned>(g_layout.joystickCount));

        if (ImGui::Button("Add button"))
        {
            pojav::Button button;
            button.name = "New Button";
            button.dynamicX = "${right} - ${width} - ${margin}";
            button.dynamicY = "${bottom} - ${height} - ${margin}";
            button.keycodes = {{-1, -1, -1, -1}};
            button.width = 56.0f;
            button.height = 56.0f;
            if (pojav::AddButton(g_layout, button))
            {
                SelectButton(static_cast<int>(g_layout.buttons.size() - 1));
                g_layoutDirty = true;
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Clone") && g_selectedIndex >= 0)
        {
            if (pojav::CloneButton(g_layout, static_cast<std::size_t>(g_selectedIndex)))
            {
                SelectButton(static_cast<int>(g_layout.buttons.size() - 1));
                g_layoutDirty = true;
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Delete") && g_selectedIndex >= 0)
        {
            pojav::RemoveButton(g_layout, static_cast<std::size_t>(g_selectedIndex));
            g_selectedIndex = g_layout.buttons.empty() ? -1 :
                std::min(g_selectedIndex, static_cast<int>(g_layout.buttons.size() - 1));
            g_nameBufferIndex = -1;
            g_layoutDirty = true;
        }

        ImGui::SameLine();
        if (ImGui::Button("Save"))
            SavePojavLayout();
        ImGui::SameLine();
        if (ImGui::Button("Reload"))
        {
            LoadPojavLayout();
            ImGui::End();
            return;
        }

        ImGui::Separator();
        ImGui::BeginChild("##control_list", ImVec2(0, 130.0f * scale), true);
        for (std::size_t i = 0; i < g_layout.buttons.size(); ++i)
        {
            char label[128];
            std::snprintf(label, sizeof(label), "%s  (key %d)", g_layout.buttons[i].name.c_str(),
                g_layout.buttons[i].keycodes[0]);
            if (ImGui::Selectable(label, g_selectedIndex == static_cast<int>(i)))
                SelectButton(static_cast<int>(i));
        }
        ImGui::EndChild();

        if (g_selectedIndex >= 0 && static_cast<std::size_t>(g_selectedIndex) < g_layout.buttons.size())
        {
            auto& button = g_layout.buttons[static_cast<std::size_t>(g_selectedIndex)];
            if (g_nameBufferIndex != g_selectedIndex)
            {
                std::snprintf(g_nameBuffer, sizeof(g_nameBuffer), "%s", button.name.c_str());
                g_nameBufferIndex = g_selectedIndex;
            }

            if (ImGui::InputText("Name", g_nameBuffer, sizeof(g_nameBuffer)))
            {
                button.name = g_nameBuffer;
                g_layoutDirty = true;
            }

            int key = button.keycodes[0];
            if (ImGui::InputInt("GLFW keycode", &key))
            {
                button.keycodes[0] = key;
                g_layoutDirty = true;
            }

            if (ImGui::SliderFloat("Width", &button.width, 24.0f, 160.0f))
                g_layoutDirty = true;
            if (ImGui::SliderFloat("Height", &button.height, 24.0f, 160.0f))
                g_layoutDirty = true;
            if (ImGui::SliderFloat("Opacity", &button.opacity, 0.05f, 1.0f))
                g_layoutDirty = true;
            if (ImGui::Checkbox("Toggle", &button.toggle))
                g_layoutDirty = true;
            if (ImGui::Checkbox("Display in game", &button.displayInGame))
                g_layoutDirty = true;

            const auto& rects = g_runtime.GetButtonRects();
            if (static_cast<std::size_t>(g_selectedIndex) < rects.size())
            {
                const float maxX = std::max(0.0f, g_screenWidth - button.width);
                const float maxY = std::max(0.0f, g_screenHeight - button.height);
                if (ImGui::SliderFloat("X position", &g_editX, 0.0f, maxX))
                {
                    button.dynamicX = std::to_string(g_editX);
                    g_layoutDirty = true;
                }
                if (ImGui::SliderFloat("Y position", &g_editY, 0.0f, maxY))
                {
                    button.dynamicY = std::to_string(g_editY);
                    g_layoutDirty = true;
                }
            }
        }
        ImGui::End();
    }

    void DrawPojavUI()
    {
        const ImVec2 screen = ImGui::GetIO().DisplaySize;
        ConfigureRuntime(screen.x, screen.y);
        DrawControlButtons();

        ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_Always);
        if (ImGui::Begin("Pojav Control", nullptr,
            ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings))
        {
            ImGui::Text("Pojav Control 0.3.0");
            ImGui::Text("%u virtual buttons", static_cast<unsigned>(g_layout.buttons.size()));
            if (ImGui::Button(g_overlayEnabled ? "Hide controls" : "Show controls"))
            {
                g_overlayEnabled = !g_overlayEnabled;
                if (!g_overlayEnabled)
                    g_runtime.CancelAll();
                std::fill(g_buttonHeld.begin(), g_buttonHeld.end(), false);
            }
            ImGui::SameLine();
            if (ImGui::Button(g_editorOpen ? "Close editor" : "Edit layout"))
                g_editorOpen = !g_editorOpen;
            if (!g_inputEvent)
                ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.2f, 1.0f), "Game keyboard adapter unavailable");
        }
        ImGui::End();

        if (g_editorOpen)
            DrawEditor();
        if (g_layoutDirty)
            ConfigureRuntime(screen.x, screen.y);
    }

    void OnOpenEditor(uintptr_t)
    {
        g_editorOpen = true;
    }

    void OnReloadLayout(uintptr_t)
    {
        LoadPojavLayout();
    }

    void OnToggleOverlay(uintptr_t)
    {
        g_overlayEnabled = !g_overlayEnabled;
        if (!g_overlayEnabled)
            g_runtime.CancelAll();
        std::fill(g_buttonHeld.begin(), g_buttonHeld.end(), false);
    }
}

ON_MOD_LOAD()
{
    logger->SetTag("PojavControl");
    logger->Info("Pojav Control 0.3.0 loading");
    LoadPojavLayout();

    if (ImGui_ImplRenderWare_Init(DrawPojavUI))
        logger->Info("Pojav Control: RenderWare UI initialized");
    else
        logger->Error("Pojav Control: RenderWare UI initialization failed");
}

ON_ALL_MODS_LOAD()
{
    void* gameHandle = aml->GetLibHandle("libGTASA.so");
    if (gameHandle)
        g_inputEvent = reinterpret_cast<InputEventFn>(
            aml->GetSym(gameHandle, "_Z14LIB_InputEvent11OSEventTypePv"));

    if (!g_inputEvent)
        logger->Print(LogP_Warn, "Pojav Control: LIB_InputEvent symbol unavailable; key injection disabled");

    g_sautils = static_cast<ISAUtils*>(GetInterface("SAUtils"));
    if (g_sautils)
    {
        const eTypeOfSettings tab = g_sautils->AddSettingsTab("Pojav Control");
        g_sautils->AddButton(tab, "Open Editor", OnOpenEditor);
        g_sautils->AddButton(tab, "Reload Pojav Layout", OnReloadLayout);
        g_sautils->AddButton(tab, "Toggle Control Overlay", OnToggleOverlay);
        logger->Info("Pojav Control: SAUtils settings tab registered");
    }
    else
    {
        logger->Print(LogP_Warn, "Pojav Control: SAUtils interface unavailable");
    }
}

ON_MOD_UNLOAD()
{
    g_runtime.CancelAll();
    ImGui_ImplRenderWare_Shutdown();
    g_layout = pojav::Layout{};
}
