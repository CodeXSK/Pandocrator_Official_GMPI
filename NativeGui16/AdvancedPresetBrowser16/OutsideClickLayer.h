#pragma once
#include "MenuPins.h"
#include <cmath>

// A normal transparent GUI control, not a global event hook. Place above the
// panel controls and below the menu. Capture is used only for a single click.
class OutsideClickLayerGui final : public MenuGraphicsBase {
 BoolGuiPin active, dismiss;
 bool armed=false;
 bool inside(Point p) {
  const auto r=getRect();
  return std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=0&&p.y>=0&&p.x<getWidth(r)&&p.y<getHeight(r);
 }
 void cancelPress(){
  if(!armed)return;
  armed=false;
  if(getGuiHost()&&getCapture())releaseCapture();
 }
 void activeChanged(){if(!active.getValue())cancelPress();}
 void fire(){if(active.getValue()&&getHost())dismiss=!dismiss.getValue();}
public:
 OutsideClickLayerGui(){
  initializePin(0,active,&OutsideClickLayerGui::activeChanged);
  initializePin(1,dismiss);
 }
 ReturnCode arrange(const Rect* r) override {cancelPress();return MenuGraphicsBase::arrange(r);}
 ReturnCode hitTest(Point p,int32_t=0) override {return active.getValue()&&inside(p)?ReturnCode::Ok:ReturnCode::Unhandled;}
 ReturnCode onPointerDown(Point p,int32_t flags) override {
  if(armed)return ReturnCode::Ok;
  if(hitTest(p)!=ReturnCode::Ok)return ReturnCode::Unhandled;
  if(!(flags&static_cast<int32_t>(gmpi::api::PointerFlags::FirstButton)))return ReturnCode::Ok;
  if(getGuiHost()){
   if(tryCapture()==ReturnCode::Ok){armed=true;return ReturnCode::Ok;}
   // Some SDK hosts set their module-capture flag before the native call.
   if(getCapture())releaseCapture();
  }
  // No capture available: still dismiss on this press, with no pending state.
  fire();return ReturnCode::Ok;
 }
 ReturnCode onPointerMove(Point p,int32_t) override {
  if(armed){if(!getGuiHost()||!getCapture()){armed=false;return hitTest(p);}return ReturnCode::Ok;}
  return hitTest(p);
 }
 ReturnCode onPointerUp(Point p,int32_t) override {
  if(!armed)return hitTest(p);
  const bool captured=getGuiHost()&&getCapture();
  cancelPress();
  if(captured)fire();
  return ReturnCode::Ok;
 }
 ReturnCode onMouseWheel(Point p,int32_t,int32_t) override {return hitTest(p);}
};
