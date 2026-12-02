#pragma once
#include "helpers/GmpiPluginEditor.h"
#include "Drawing.h"
#include "MenuUtf8.h"
#include <map>
#include <functional>
#include <cstring>
#include <type_traits>
#include <cmath>
#include <string>
#include <cstdint>
using namespace gmpi;
using namespace gmpi::drawing;
using namespace gmpi::editor;
struct MenuPinBase {
 std::function<void()> changed;
 std::function<void(int,const void*)> send;
 virtual bool receive(int,const void*,bool)=0;
 virtual ~MenuPinBase()=default;
};
template<class T> struct MenuPin : MenuPinBase {
 T value{};
 const T& getValue() const {return value;}
 bool receive(int n,const void* p,bool notify) override {
  if(n<0||(n&&!p))return false;
  T v{};
  if constexpr(std::is_same_v<T,std::wstring>){if(n>16*1024*1024)return false;if(n)v=menu_utf8::decode(std::string_view(static_cast<const char*>(p),static_cast<size_t>(n)));}
  else if constexpr(std::is_same_v<T,bool>){if(n==1){uint8_t b;std::memcpy(&b,p,1);v=b!=0;}else if(n==4){int32_t b;std::memcpy(&b,p,4);v=b!=0;}else return false;}
  else {if(n!=sizeof(T))return false;std::memcpy(&v,p,n);}
  if(value!=v){value=std::move(v);if(notify&&changed)changed();}return true;
 }
 void sendPinUpdate(){if(!send)return;const T v=value;if constexpr(std::is_same_v<T,std::wstring>){auto bytes=menu_utf8::encode(v);send(static_cast<int>(bytes.size()),bytes.data());}else send(sizeof(v),&v);}
 MenuPin& operator=(T v){if(value!=v){value=std::move(v);sendPinUpdate();}return *this;}
};
using IntGuiPin=MenuPin<int32_t>;using BoolGuiPin=MenuPin<bool>;using FloatGuiPin=MenuPin<float>;using StringGuiPin=MenuPin<std::wstring>;
template<class Base> class MenuPins: public Base {
 std::map<int,MenuPinBase*> map;
public:
 template<class T> void initializePin(int id,MenuPin<T>& p){map[id]=&p;p.send=[this,id](int n,const void* d){if(this->editorHost.get())this->editorHost->setPin(id,0,n,static_cast<const uint8_t*>(d));};}
 template<class T,class D> void initializePin(int id,MenuPin<T>& p,void(D::*cb)()){initializePin(id,p);p.changed=[this,cb]{(static_cast<D*>(this)->*cb)();};}
 void setDefault(int id,int n,const void* p){map.at(id)->receive(n,p,false);}
 ReturnCode setPin(int32_t id,int32_t voice,int32_t n,const uint8_t* p) override {auto i=map.find(id);return voice==0&&i!=map.end()&&i->second->receive(n,p,true)?ReturnCode::Ok:ReturnCode::Fail;}
 ReturnCode notifyPin(int32_t id,int32_t voice) override{return voice==0&&map.count(id)?ReturnCode::Ok:ReturnCode::Fail;}
 auto getHost(){return this->editorHost.get();}
};
using MenuInvisibleBase=MenuPins<PluginEditorNoGui>;
class MenuGraphicsBase: public MenuPins<PluginEditor>{
public:
 MenuGraphicsBase(){bounds={0,0,0,0};}
 Rect getRect() const{return bounds;}
 bool getGuiHost(){return drawingHost.get()!=nullptr;}
 void invalidateRect(){if(drawingHost.get())drawingHost->invalidateRect(nullptr);}
 ReturnCode tryCapture(){return inputHost.get()?inputHost->setCapture():ReturnCode::Fail;}
 bool getCapture(){bool b=false;if(inputHost.get())inputHost->getCapture(b);return b;}
 void releaseCapture(){if(inputHost.get())inputHost->releaseCapture();}
 ReturnCode arrange(const Rect* r) override {if(!r||!std::isfinite(r->left)||!std::isfinite(r->top)||!std::isfinite(r->right)||!std::isfinite(r->bottom))return ReturnCode::Fail;auto result=PluginEditor::arrange(r);if(result==ReturnCode::Ok)invalidateRect();return result;}
};
inline int numericSetting(float v,int max){return !std::isfinite(v)||v<0||v>max?0:static_cast<int>(std::floor(static_cast<double>(v)+0.5));}
inline float headerAlpha(float v){return !std::isfinite(v)?1.f:v<0?0.f:v>1?1.f:v;}
