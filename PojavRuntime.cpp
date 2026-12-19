#include "PojavRuntime.h"
#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <map>
#include <string>
#include <utility>
namespace pojav { namespace {
class Expr {
 const std::string& s; std::size_t p=0; float density;
 void ws(){while(p<s.size()&&std::isspace(static_cast<unsigned char>(s[p])))++p;}
 bool eat(char c){ws();if(p<s.size()&&s[p]==c){++p;return true;}return false;}
 float expr(){float v=term();for(;;){if(eat('+'))v+=term();else if(eat('-'))v-=term();else return v;}}
 float term(){float v=factor();for(;;){if(eat('*'))v*=factor();else if(eat('/')){float d=factor();if(std::fabs(d)<1e-7f)throw 1;v/=d;}else return v;}}
 float factor(){ws();if(eat('+'))return factor();if(eat('-'))return -factor();if(eat('(')){float v=expr();if(!eat(')'))throw 1;return v;}
  if(p<s.size()&&std::isalpha(static_cast<unsigned char>(s[p]))){std::size_t b=p;while(p<s.size()&&std::isalpha(static_cast<unsigned char>(s[p])))++p;std::string fn=s.substr(b,p-b);if(!eat('('))throw 1;float v=expr();if(!eat(')'))throw 1;if(fn=="px")return v*density;if(fn=="dp")return v/density;throw 1;}
  const char* begin=s.c_str()+p;char* end=nullptr;float v=std::strtof(begin,&end);if(end==begin||!std::isfinite(v))throw 1;p+=static_cast<std::size_t>(end-begin);return v;
 }
public: Expr(const std::string& x,float d):s(x),density(d){} float run(){float v=expr();ws();if(p!=s.size()||!std::isfinite(v))throw 1;return v;}
};
bool Position(const std::string& raw,const std::map<std::string,float>& vars,float density,float& out){
 std::string s;for(std::size_t i=0;i<raw.size();){if(raw[i]=='$'&&i+1<raw.size()&&raw[i+1]=='{'){auto e=raw.find('}',i+2);if(e==std::string::npos)return false;auto k=raw.substr(i+2,e-i-2);auto it=vars.find(k);if(it==vars.end())return false;s+=std::to_string(it->second);i=e+1;}else{s+=raw[i++];}}
 try{out=Expr(s,density).run();return true;}catch(...){return false;}
}
}
Runtime::Runtime(KeySink sink):m_sink(std::move(sink)){}
bool Runtime::Configure(const Layout& layout,float sw,float sh,float density,float marginDp){
 if (sw <= 0 || sh <= 0 || density <= 0) return false;
 m_buttons = layout.buttons;
 m_rects.clear();
 m_toggleStates.assign(m_buttons.size(), false);
 m_pointers.clear();
 m_rects.reserve(m_buttons.size());
 for(const auto& b:m_buttons){float w=b.width*density,h=b.height*density;std::map<std::string,float> v={{"top",0},{"left",0},{"right",sw-w},{"bottom",sh-h},{"width",w},{"height",h},{"screen_width",sw},{"screen_height",sh},{"margin",marginDp*density},{"preferred_scale",layout.scaledAt}};float x=0,y=0;if(!Position(b.dynamicX,v,density,x)||!Position(b.dynamicY,v,density,y))return false;m_rects.push_back({x,y,x+w,y+h});}
 return true;
}
void Runtime::EmitKeys(const Button& b,bool down){if(!m_sink)return;for(int key:b.keycodes)if(key>=0)m_sink(key,down);}
void Runtime::PressButton(int i){if(i<0||static_cast<std::size_t>(i)>=m_buttons.size())return;auto& b=m_buttons[i];if(b.toggle){m_toggleStates[i]=!m_toggleStates[i];EmitKeys(b,m_toggleStates[i]);}else EmitKeys(b,true);}
void Runtime::ReleaseButton(int i){if(i<0||static_cast<std::size_t>(i)>=m_buttons.size())return;const auto& b=m_buttons[i];if(!b.toggle)EmitKeys(b,false);}
void Runtime::PointerDown(int id,float x,float y){if(m_pointers.count(id))PointerUp(id);int hit=-1;for(std::size_t i=0;i<m_rects.size();++i)if(m_rects[i].Contains(x,y)){hit=static_cast<int>(i);break;}m_pointers[id]={hit};if(hit>=0)PressButton(hit);}
void Runtime::PointerMove(int id,float x,float y){auto it=m_pointers.find(id);if(it==m_pointers.end())return;if(it->second.button>=0&&!m_buttons[it->second.button].swipeable)return;int next=-1;for(std::size_t i=0;i<m_rects.size();++i)if(m_buttons[i].swipeable&&m_rects[i].Contains(x,y)){next=static_cast<int>(i);break;}if(next==it->second.button)return;if(it->second.button>=0)ReleaseButton(it->second.button);it->second.button=next;if(next>=0)PressButton(next);}
void Runtime::PointerUp(int id){auto it=m_pointers.find(id);if(it==m_pointers.end())return;if(it->second.button>=0)ReleaseButton(it->second.button);m_pointers.erase(it);}
void Runtime::CancelAll(){for(const auto& p:m_pointers)if(p.second.button>=0)ReleaseButton(p.second.button);m_pointers.clear();for(std::size_t i=0;i<m_toggleStates.size();++i)if(m_toggleStates[i]){EmitKeys(m_buttons[i],false);m_toggleStates[i]=false;}}
}
