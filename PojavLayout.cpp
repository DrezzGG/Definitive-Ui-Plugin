#include "PojavLayout.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <utility>
namespace pojav { namespace {
bool num(const nlohmann::json&j,const char*k,float&v){auto i=j.find(k);if(i==j.end())return true;if(!i->is_number())return false;v=i->get<float>();return std::isfinite(v);}
bool boo(const nlohmann::json&j,const char*k,bool&v){auto i=j.find(k);if(i==j.end())return true;if(!i->is_boolean())return false;v=i->get<bool>();return true;}
bool str(const nlohmann::json&j,const char*k,std::string&v){auto i=j.find(k);if(i==j.end())return true;if(!i->is_string())return false;v=i->get<std::string>();return true;}
bool col(const nlohmann::json&j,const char*k,std::int32_t&v){auto i=j.find(k);if(i==j.end())return true;if(!i->is_number_integer())return false;auto n=i->get<std::int64_t>();if(n<std::numeric_limits<std::int32_t>::min()||n>std::numeric_limits<std::uint32_t>::max())return false;v=static_cast<std::int32_t>(static_cast<std::uint32_t>(n));return true;}
bool parseButton(const nlohmann::json&j,Button&b,std::string&e,std::size_t n){
 if(!j.is_object()){e="button "+std::to_string(n)+" is not an object";return false;} b.source=j;
 if(!str(j,"name",b.name)||!str(j,"dynamicX",b.dynamicX)||!str(j,"dynamicY",b.dynamicY)){e="invalid button string field";return false;}
 auto k=j.find("keycodes");if(k!=j.end()){if(!k->is_array()||k->size()>4){e="invalid keycodes in button "+std::to_string(n);return false;}for(std::size_t x=0;x<k->size();++x){if(!(*k)[x].is_number_integer()){e="non-integer keycode";return false;}b.keycodes[x]=(*k)[x].get<int>();}}
 if(!num(j,"opacity",b.opacity)||!num(j,"width",b.width)||!num(j,"height",b.height)||!num(j,"strokeWidth",b.strokeWidth)||!num(j,"cornerRadius",b.cornerRadius)||!col(j,"bgColor",b.bgColor)||!col(j,"strokeColor",b.strokeColor)||!boo(j,"isToggle",b.toggle)||!boo(j,"displayInGame",b.displayInGame)||!boo(j,"displayInMenu",b.displayInMenu)||!boo(j,"isSwipeable",b.swipeable)||!boo(j,"passThruEnabled",b.passThrough)){e="invalid property type in button "+std::to_string(n);return false;}
 if(b.name.empty())b.name="button_"+std::to_string(n);
 if(b.opacity<0||b.opacity>1||b.width<=0||b.height<=0||b.width>4096||b.height>4096||b.strokeWidth<0||b.cornerRadius<0){e="out-of-range button value";return false;}return true;
}
bool count(const nlohmann::json&j,const char*k,std::size_t&n,std::string&e){auto i=j.find(k);if(i==j.end()){n=0;return true;}if(!i->is_array()){e=std::string(k)+" must be an array";return false;}n=i->size();return true;}
}
bool ParseLayout(const nlohmann::json&j,Layout&o,std::string&e){o=Layout{};if(!j.is_object()){e="layout root must be an object";return false;}o.source=j;auto v=j.find("version");if(v==j.end()||!v->is_number_integer()||v->get<int>()!=8){e="only Pojav JSON version 8 is supported";return false;}o.version=8;if(!num(j,"scaledAt",o.scaledAt)||o.scaledAt<=0||o.scaledAt>500){e="invalid scaledAt";return false;}auto a=j.find("mControlDataList");if(a!=j.end()){if(!a->is_array()||a->size()>256){e="mControlDataList invalid or exceeds 256 controls";return false;}o.buttons.reserve(a->size());for(std::size_t n=0;n<a->size();++n){Button b;if(!parseButton((*a)[n],b,e,n))return false;o.buttons.emplace_back(std::move(b));}}if(!count(j,"mDrawerDataList",o.drawerCount,e)||!count(j,"mJoystickDataList",o.joystickCount,e))return false;if(o.drawerCount>64||o.joystickCount>32){e="too many drawers or joysticks";return false;}return true;}
bool LoadLayout(const char*p,Layout&o,std::string&e){std::ifstream f(p,std::ios::binary);if(!f){e=std::string("cannot open layout: ")+p;return false;}try{nlohmann::json j;f>>j;return ParseLayout(j,o,e);}catch(const std::exception&x){e=x.what();return false;}}

bool SaveLayout(const char* path,Layout& layout,std::string& error){
 try{
  nlohmann::json root=layout.source.is_object()?layout.source:nlohmann::json::object();
  root["version"]=8;root["scaledAt"]=layout.scaledAt;
  nlohmann::json list=nlohmann::json::array();
  for(const auto& b:layout.buttons){
   nlohmann::json item=b.source.is_object()?b.source:nlohmann::json::object();
   item["name"]=b.name;item["dynamicX"]=b.dynamicX;item["dynamicY"]=b.dynamicY;
   item["keycodes"]=nlohmann::json::array({b.keycodes[0],b.keycodes[1],b.keycodes[2],b.keycodes[3]});
   item["opacity"]=b.opacity;item["width"]=b.width;item["height"]=b.height;
   item["strokeWidth"]=b.strokeWidth;item["cornerRadius"]=b.cornerRadius;
   item["bgColor"]=b.bgColor;item["strokeColor"]=b.strokeColor;
   item["isToggle"]=b.toggle;item["displayInGame"]=b.displayInGame;item["displayInMenu"]=b.displayInMenu;
   item["isSwipeable"]=b.swipeable;item["passThruEnabled"]=b.passThrough;
   list.push_back(std::move(item));
  }
  root["mControlDataList"]=std::move(list);
  const std::string temp=std::string(path)+".tmp";
  {std::ofstream out(temp,std::ios::binary|std::ios::trunc);if(!out){error="cannot create temporary layout file";return false;}out << root.dump(2) << std::endl;out.flush();if(!out){error="failed writing temporary layout file";return false;}}
  if(std::rename(temp.c_str(),path)!=0){std::remove(temp.c_str());error="cannot replace layout file";return false;}
  layout.source=std::move(root);return true;
 }catch(const std::exception& ex){error=ex.what();return false;}
}
bool AddButton(Layout& layout,const Button& button){if(layout.buttons.size()>=256)return false;layout.buttons.push_back(button);return true;}
bool CloneButton(Layout& layout,std::size_t index){if(index>=layout.buttons.size()||layout.buttons.size()>=256)return false;Button copy=layout.buttons[index];copy.source=nlohmann::json::object();copy.name="Copy of "+copy.name;copy.dynamicX="0.5 * ${screen_width}";copy.dynamicY="0.5 * ${screen_height}";layout.buttons.push_back(std::move(copy));return true;}
bool RemoveButton(Layout& layout,std::size_t index){if(index>=layout.buttons.size())return false;layout.buttons.erase(layout.buttons.begin()+static_cast<std::ptrdiff_t>(index));return true;}

}
