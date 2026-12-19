#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
namespace pojav {
struct Button { nlohmann::json source=nlohmann::json::object(); std::string name,dynamicX,dynamicY; std::array<int,4> keycodes{{-1,-1,-1,-1}}; float opacity=1,width=50,height=50,strokeWidth=0,cornerRadius=0; std::int32_t bgColor=0x4D000000,strokeColor=-1; bool toggle=false,displayInGame=true,displayInMenu=true,swipeable=false,passThrough=false; };
struct Layout { nlohmann::json source=nlohmann::json::object(); int version=0; float scaledAt=100; std::vector<Button> buttons; std::size_t drawerCount=0,joystickCount=0; };
bool ParseLayout(const nlohmann::json&,Layout&,std::string&);
bool LoadLayout(const char*,Layout&,std::string&);
bool SaveLayout(const char*,Layout&,std::string&);
bool AddButton(Layout&,const Button&);
bool CloneButton(Layout&,std::size_t);
bool RemoveButton(Layout&,std::size_t);
}
