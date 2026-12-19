#pragma once
#include "PojavLayout.h"
#include <cstdint>
#include <functional>
#include <unordered_map>
#include <vector>
namespace pojav {
struct Rect { float left=0,top=0,right=0,bottom=0; bool Contains(float x,float y)const{return x>=left&&x<=right&&y>=top&&y<=bottom;} };
class Runtime {
public:
 using KeySink=std::function<void(int,bool)>;
 explicit Runtime(KeySink sink);
 bool Configure(const Layout& layout,float screenWidth,float screenHeight,float density=1.0f,float marginDp=8.0f);
 void PointerDown(int pointerId,float x,float y);
 void PointerMove(int pointerId,float x,float y);
 void PointerUp(int pointerId);
 void CancelAll();
 const std::vector<Rect>& GetButtonRects()const{return m_rects;}
private:
 struct PointerState { int button=-1; };
 void PressButton(int index);
 void ReleaseButton(int index);
 void EmitKeys(const Button& button,bool down);
 std::vector<Button> m_buttons;
 std::vector<Rect> m_rects;
 std::unordered_map<int,PointerState> m_pointers;
 std::vector<bool> m_toggleStates;
 KeySink m_sink;
};
}
