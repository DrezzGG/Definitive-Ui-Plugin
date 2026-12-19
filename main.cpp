#include <mod/amlmod.h>
#include <mod/config.h>
#include <mod/logger.h>

#include <nlohmann/json.hpp>

#include <cstdio>
#include <fstream>
#include <string>
#include <stdexcept>

MYMODCFGNAME(net.drezz.pojavcontrol, PojavControl, 0.1.0, Drezz, net.drezz.pojavcontrol)

BEGIN_DEPLIST()
ADD_DEPENDENCY_VER(net.rusjj.aml, 1.2)
END_DEPLIST()

namespace
{
    using json = nlohmann::json;
    constexpr const char* kLayoutPath = "game/files/Custom Pojav Control/default.json";

    bool ReadInteger(const json& object, const char* key, int& output)
    {
        const auto it = object.find(key);
        if (it == object.end() || !it->is_number_integer())
            return false;
        output = it->get<int>();
        return true;
    }

    void InspectControlList(const json& root, const char* key, const char* label)
    {
        const auto it = root.find(key);
        if (it == root.end() || !it->is_array())
        {
            logger->Print(LogP_Warn, "Pojav JSON: %s missing or invalid", key);
            return;
        }

        logger->Info("Pojav JSON: %s=%u", label, static_cast<unsigned>(it->size()));
        for (size_t i = 0; i < it->size(); ++i)
        {
            const json& item = (*it)[i];
            if (!item.is_object())
                continue;

            std::string name = item.value("name", std::string("(unnamed)"));
            if (key == std::string("mControlDataList"))
            {
                int keyCount = 0;
                const auto keys = item.find("keycodes");
                if (keys != item.end() && keys->is_array())
                    keyCount = static_cast<int>(keys->size());

                const bool toggle = item.value("isToggle", false);
                const float opacity = item.value("opacity", 1.0f);
                logger->Info("Control[%u]: name=%s keycodes=%d toggle=%d opacity=%.2f",
                    static_cast<unsigned>(i), name.c_str(), keyCount, toggle ? 1 : 0, opacity);
            }
        }
    }

    bool LoadPojavLayout()
    {
        std::ifstream input(kLayoutPath, std::ios::binary);
        if (!input.good())
        {
            logger->Print(LogP_Warn, "Pojav layout not found: %s", kLayoutPath);
            return false;
        }

        try
        {
            json root;
            input >> root;
            if (!root.is_object())
                throw std::runtime_error("layout root is not an object");

            int version = -1;
            ReadInteger(root, "version", version);
            if (version != 8)
            {
                logger->Print(LogP_Warn, "This bootstrap requires Pojav layout version 8; found: %d", version);
                return false;
            }

            logger->Info("Pojav Control: loaded JSON layout version %d", version);
            InspectControlList(root, "mControlDataList", "buttons");
            InspectControlList(root, "mDrawerDataList", "drawers");
            InspectControlList(root, "mJoystickDataList", "joysticks");
            return true;
        }
        catch (const std::exception& error)
        {
            logger->Error("Pojav JSON parse failed: %s", error.what());
            return false;
        }
    }
}

ON_MOD_LOAD()
{
    logger->SetTag("PojavControl");
    logger->Info("Pojav Control 0.1.0 loaded");
    logger->Info("Native ABI: %s", sizeof(void*) == 8 ? "arm64-v8a" : "armeabi-v7a");
    LoadPojavLayout();
}

ON_MOD_UNLOAD()
{
    // No game-owned resources are allocated by this bootstrap build.
}
