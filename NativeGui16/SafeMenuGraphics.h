#pragma once
#include "MenuPins.h"
#include <array>
#include <string_view>
struct MenuRoundedRect: gmpi::drawing::RoundedRect {
 MenuRoundedRect(Rect r,float a):gmpi::drawing::RoundedRect{r,a,a}{}
 MenuRoundedRect(float x,float y,float x2,float y2,float a):MenuRoundedRect(Rect{x,y,x2,y2},a){}
};
class SafeMenuGraphics: public Graphics {
public:
 explicit SafeMenuGraphics(gmpi::drawing::api::IDeviceContext* dc){native=dc;}
 auto CreateSolidColorBrush(Color c){return createSolidColorBrush(c);}
 void FillRoundedRectangle(MenuRoundedRect r,SolidColorBrush b){if(b)fillRoundedRectangle(r,b);}
 void DrawRoundedRectangle(MenuRoundedRect r,SolidColorBrush b,float w=1){if(b)drawRoundedRectangle(r,b,w);}
 void FillRectangle(Rect r,SolidColorBrush b){if(b)fillRectangle(r,b);}
 void DrawLine(float x,float y,float x2,float y2,SolidColorBrush b,float w=1){if(b)drawLine(x,y,x2,y2,b,w);}
 void DrawTextU(std::string s,TextFormat f,Rect r,SolidColorBrush b,int32_t flags){if(f&&b)drawTextU(s,f,r,b,flags);}
 void PushAxisAlignedClip(Rect r){pushAxisAlignedClip(r);}
 void PopAxisAlignedClip(){popAxisAlignedClip();}
 auto GetTransform(){return getTransform();}
 void SetTransform(Matrix3x2 m){setTransform(m);}
 TextFormat menuFont(float size,const char* family,bool){auto f=getFactory();if(!AccessPtr::get(f))return {};return f.createTextFormat(size,std::array<std::string_view,4>{family,"Arial","Segoe UI","Helvetica"},FontWeight::Regular,FontStyle::Normal,FontStretch::Normal,FontFlags::SystemHeight);}
};
