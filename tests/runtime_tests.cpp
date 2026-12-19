#include "PojavLayout.h"
#include "PojavRuntime.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <utility>
#include <vector>
int main(){
 using namespace pojav;
 nlohmann::json root={
  {"version",8},{"scaledAt",100.0},{"customRootField","preserve-me"},
  {"mControlDataList",nlohmann::json::array({
   {{"name","W"},{"dynamicX","${margin} * 2 + ${width}"},{"dynamicY","${bottom} - ${margin} * 3 - ${height} * 2"},{"keycodes",{87,-1,-1,-1}},{"opacity",0.72},{"width",50.0},{"height",50.0}},
   {{"name","TOGGLE"},{"dynamicX","0"},{"dynamicY","0"},{"keycodes",{65,-1,-1,-1}},{"isToggle",true},{"width",40.0},{"height",40.0}}
  })},
  {"mDrawerDataList",nlohmann::json::array({nlohmann::json::object()})},
  {"mJoystickDataList",nlohmann::json::array()}
 };
 Layout layout;std::string error;
 assert(ParseLayout(root,layout,error));
 assert(layout.buttons.size()==2&&layout.drawerCount==1);
 std::vector<std::pair<int,bool>> events;
 Runtime runtime([&](int key,bool down){events.emplace_back(key,down);});
 assert(runtime.Configure(layout,1000,600,1.0f,8.0f));
 const auto& rects=runtime.GetButtonRects();
 assert(rects.size()==2);
 assert(rects[0].Contains(70,430));
 runtime.PointerDown(1,70,430);
 assert(events.size()==1&&events.back()==std::make_pair(87,true));
 runtime.PointerUp(1);
 assert(events.size()==2&&events.back()==std::make_pair(87,false));
 runtime.PointerDown(2,10,10);
 runtime.PointerUp(2);
 assert(events.size()==3&&events.back()==std::make_pair(65,true));
 runtime.PointerDown(2,10,10);
 runtime.PointerUp(2);
 assert(events.size()==4&&events.back()==std::make_pair(65,false));
 assert(CloneButton(layout,0));
 assert(layout.buttons.size()==3);
 assert(RemoveButton(layout,2));
 Button added;added.name="NEW";added.dynamicX="0";added.dynamicY="0";added.keycodes[0]=66;
 assert(AddButton(layout,added));
 assert(SaveLayout("/tmp/pojav-control-test.json",layout,error));
 std::ifstream saved("/tmp/pojav-control-test.json");nlohmann::json savedRoot;saved>>savedRoot;
 assert(savedRoot["customRootField"]=="preserve-me");
 assert(savedRoot["mDrawerDataList"].size()==1);
 assert(savedRoot["mControlDataList"].size()==3);
 std::remove("/tmp/pojav-control-test.json");
 return 0;
}
