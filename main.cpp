#include <mod/amlmod.h>
#include <mod/logger.h>
#include "PojavLayout.h"
#include <string>
MYMODCFGNAME(net.drezz.pojavcontrol, PojavControl, 0.2.0, Drezz, net.drezz.pojavcontrol)
BEGIN_DEPLIST()
ADD_DEPENDENCY_VER(net.rusjj.aml, 1.2)
END_DEPLIST()
namespace {
constexpr const char* kLayoutPath="game/files/Custom Pojav Control/default.json";
pojav::Layout g_layout;
void LoadPojavLayout(){
 std::string error;
 if(!pojav::LoadLayout(kLayoutPath,g_layout,error)){logger->Print(LogP_Warn,"Pojav Control: layout unavailable: %s",error.c_str());return;}
 logger->Info("Pojav Control: JSON v%d loaded",g_layout.version);
 logger->Info("Pojav Control: buttons=%u drawers=%u joysticks=%u scale=%.1f",static_cast<unsigned>(g_layout.buttons.size()),static_cast<unsigned>(g_layout.drawerCount),static_cast<unsigned>(g_layout.joystickCount),g_layout.scaledAt);
 for(std::size_t i=0;i<g_layout.buttons.size();++i){const auto& b=g_layout.buttons[i];logger->Info("Button[%u] %s keys=[%d,%d,%d,%d] size=%.1fx%.1f opacity=%.2f toggle=%d",static_cast<unsigned>(i),b.name.c_str(),b.keycodes[0],b.keycodes[1],b.keycodes[2],b.keycodes[3],b.width,b.height,b.opacity,b.toggle?1:0);}
}
}
ON_MOD_LOAD(){logger->SetTag("PojavControl");logger->Info("Pojav Control 0.2.0 loaded");logger->Info("Native ABI: %s",sizeof(void*)==8?"arm64-v8a":"armeabi-v7a");LoadPojavLayout();}
ON_MOD_UNLOAD(){g_layout=pojav::Layout{};}
