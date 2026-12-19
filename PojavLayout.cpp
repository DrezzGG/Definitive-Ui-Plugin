#include "PojavLayout.h"
#include <cmath>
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
}
