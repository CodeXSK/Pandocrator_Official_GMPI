#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "MenuPins.h"
#include "MenuSize.h"

#include "SafeMenuGraphics.h"
#include "DropdownModel.h"
#include "MenuPins.h"
#include <optional>
using namespace gmpi;


#include "OutsideClickLayer.h"

class ModernDropdownGui final : public MenuGraphicsBase {
 IntGuiPin choice;
 BoolGuiPin menuOpen, dismissRequest, showArrow;
 bool outsideReady=false, lastDismiss=false;
 void publishOpen(){if(outsideReady&&getHost())menuOpen=showMenu.getValue();}
 void outsideDismiss(){
  const bool v=dismissRequest.getValue();
  const bool changed=v!=lastDismiss;lastDismiss=v;
  if(!outsideReady||!changed||!showMenu.getValue()||selecting)return;
  showMenu=false;onVisibility();
 }
 FloatGuiPin layoutMode, maxRows, maxColumns, direction, headerOpacity, headerBorderOpacity;
 StringGuiPin items, backgroundColor, borderColor, textColor, selectedColor, hoverColor, selectedText, headerColor, headerText, arrowColor, checkColor, scrollbarThumb, scrollbarTrack, disabledColor, groupColor, separatorColor, fontFamily;
 BoolGuiPin writable, greyed, showMenu, keepOpen, closeOnSelect, showHeader, showCheck, hideEmoji, centerText;
 FloatGuiPin rowHeight, columnWidth, fontSize, radius, opacity, backgroundOpacity, headerHeight, headerWidth;
 int effectiveDirection(){return numericSetting(direction.getValue(),3);}
 int effectiveLayout(){return numericSetting(layoutMode.getValue(),1);}
 std::vector<dropdown::Entry> entries;
 int offset=0, hovered=-1; bool headerHovered=false, dragging=false, selecting=false; float grab=0;
 dropdown::Layout geom() {const auto r=getRect();return dropdown::layout(getWidth(r),getHeight(r),showHeader.getValue(),headerHeight.getValue(),headerWidth.getValue(),rowHeight.getValue(),columnWidth.getValue(),numericSetting(maxRows.getValue(),65536),numericSetting(maxColumns.getValue(),65536),effectiveLayout()==0,static_cast<int>(entries.size()),offset,effectiveDirection());}
 static Rect rect(dropdown::Box b){return Rect(b.x,b.y,b.x+b.w,b.y+b.h);}
 bool editable(){return writable.getValue()&&!greyed.getValue();}
 void repaint(){if(getGuiHost())invalidateRect();}
 void stopDrag(){if(!dragging)return;dragging=false;if(getGuiHost()&&getCapture())releaseCapture();}
 void clearHover(){hovered=-1;headerHovered=false;}
 void refresh(){stopDrag();offset=geom().offset;clearHover();repaint();}
 int selectedIndex(){for(size_t i=0;i<entries.size();++i)if(entries[i].selectable()&&entries[i].id==choice.getValue())return static_cast<int>(i);return -1;}
 void reveal(){auto l=geom();offset=l.reveal(selectedIndex());}
 void onChoice(){if(!selecting)reveal();repaint();}
 void onItems(){stopDrag();entries=dropdown::parse(items.getValue());clearHover();offset=geom().offset;reveal();repaint();}
 void onVisibility(){stopDrag();clearHover();if(showMenu.getValue())reveal();repaint();publishOpen();}
 void setOpen(bool v){if(showMenu.getValue()!=v)showMenu=v;onVisibility();}
 Color tint(const StringGuiPin& p,uint32_t fallback,float multiplier=1.f){auto s=p.getValue();if(!s.empty()&&s.front()==L'#')s.erase(0,1);uint32_t val=fallback;if(s.size()==6&&s.find_first_not_of(L"0123456789abcdefABCDEF")==std::wstring::npos)val=static_cast<uint32_t>(std::stoul(s,nullptr,16));return colorFromHex(val,dropdown::bounded(opacity.getValue(),0,1,1)*multiplier);}
 std::string label(const std::wstring& s){return presetUtf8(hideEmoji.getValue()?presetDisplayLabel(s):s);}
 void setOffset(int v){auto l=geom();const int n=std::clamp(v,0,l.limit);if(n!=offset){offset=n;clearHover();repaint();}}
 void dragTo(const dropdown::Layout& l,Point p){setOffset(l.drag(l.horizontal?p.x-l.track.x:p.y-l.track.y,grab));}
 float rr(dropdown::Box b,float factor=1){return dropdown::bounded(radius.getValue(),0,1000,8)*factor>0 ? (std::min)(dropdown::bounded(radius.getValue(),0,1000,8)*factor,0.5f*(std::min)(b.w,b.h)):0.f;}
public:
 ModernDropdownGui(){
#define PIN(N,P) initializePin(N,P)
#define CB(N,P,F) initializePin(N,P,&ModernDropdownGui::F)
 CB(0,choice,onChoice);CB(1,items,onItems);CB(2,writable,refresh);CB(3,greyed,refresh);
 CB(4,showMenu,onVisibility);PIN(5,keepOpen);PIN(6,closeOnSelect);CB(7,showHeader,refresh);
 CB(8,layoutMode,refresh);CB(9,maxRows,refresh);CB(10,maxColumns,refresh);
 CB(11,rowHeight,refresh);CB(12,columnWidth,refresh);CB(13,fontSize,refresh);CB(14,radius,refresh);
 CB(15,opacity,refresh);CB(16,backgroundOpacity,refresh);CB(17,headerHeight,refresh);CB(18,headerWidth,refresh);
 CB(19,backgroundColor,refresh);CB(20,borderColor,refresh);CB(21,textColor,refresh);CB(22,selectedColor,refresh);CB(23,hoverColor,refresh);CB(24,selectedText,refresh);CB(25,headerColor,refresh);CB(26,headerText,refresh);CB(27,arrowColor,refresh);CB(28,checkColor,refresh);CB(29,scrollbarThumb,refresh);CB(30,scrollbarTrack,refresh);CB(31,disabledColor,refresh);CB(32,groupColor,refresh);CB(33,separatorColor,refresh);CB(34,fontFamily,refresh);CB(35,showCheck,refresh);CB(36,hideEmoji,refresh);CB(37,centerText,refresh);CB(38,direction,refresh);CB(39,headerOpacity,refresh);CB(40,headerBorderOpacity,refresh);
 PIN(41,menuOpen);CB(42,dismissRequest,outsideDismiss);CB(43,showArrow,refresh);
#undef PIN
#undef CB
  // XML defaults, even before the host sends initial pin updates.
  { const bool v=true; setDefault(2,sizeof(v),&v); }
  { const bool v=true; setDefault(6,sizeof(v),&v); }
  { const bool v=true; setDefault(7,sizeof(v),&v); }
  { const float v=28.0f; setDefault(11,sizeof(v),&v); }
  { const float v=180.0f; setDefault(12,sizeof(v),&v); }
  { const float v=13.0f; setDefault(13,sizeof(v),&v); }
  { const float v=8.0f; setDefault(14,sizeof(v),&v); }
  { const float v=1.0f; setDefault(15,sizeof(v),&v); }
  { const float v=1.0f; setDefault(16,sizeof(v),&v); }
  { const float v=28.0f; setDefault(17,sizeof(v),&v); }
  { const char v[]="17191E"; setDefault(19,sizeof(v)-1,v); }
  { const char v[]="383C46"; setDefault(20,sizeof(v)-1,v); }
  { const char v[]="E1E5EB"; setDefault(21,sizeof(v)-1,v); }
  { const char v[]="34445B"; setDefault(22,sizeof(v)-1,v); }
  { const char v[]="292E38"; setDefault(23,sizeof(v)-1,v); }
  { const char v[]="E1E5EB"; setDefault(24,sizeof(v)-1,v); }
  { const char v[]="22262E"; setDefault(25,sizeof(v)-1,v); }
  { const char v[]="E1E5EB"; setDefault(26,sizeof(v)-1,v); }
  { const char v[]="9CA9BB"; setDefault(27,sizeof(v)-1,v); }
  { const char v[]="24D7F2"; setDefault(28,sizeof(v)-1,v); }
  { const char v[]="24D7F2"; setDefault(29,sizeof(v)-1,v); }
  { const char v[]="22262E"; setDefault(30,sizeof(v)-1,v); }
  { const char v[]="777B83"; setDefault(31,sizeof(v)-1,v); }
  { const char v[]="9CA9BB"; setDefault(32,sizeof(v)-1,v); }
  { const char v[]="383C46"; setDefault(33,sizeof(v)-1,v); }
  { const char v[]="Arial"; setDefault(34,sizeof(v)-1,v); }
  { const bool v=true; setDefault(35,sizeof(v),&v); }
  { const bool v=true; setDefault(36,sizeof(v),&v); }
  { const float v=1.0f; setDefault(39,sizeof(v),&v); }
  { const float v=1.0f; setDefault(40,sizeof(v),&v); }
  { const bool v=true; setDefault(43,sizeof(v),&v); }
 }
 ReturnCode initialize() override {
  const auto result=MenuGraphicsBase::initialize();
  if(result==ReturnCode::Ok){onItems();lastDismiss=dismissRequest.getValue();outsideReady=true;if(getHost()){if(menuOpen.getValue()==showMenu.getValue())menuOpen.sendPinUpdate();else publishOpen();}if(getGuiHost())invalidateRect();}
  return result;
 }
 ReturnCode measure(const Size* available,Size* out) override {
  if(!available||!out)return ReturnCode::Fail;
  *out=Size{menu_size::axis(available->width),menu_size::axis(available->height)};
  return ReturnCode::Ok;
 }
 ReturnCode arrange(const Rect* r) override {stopDrag();auto result=MenuGraphicsBase::arrange(r);offset=geom().offset;reveal();clearHover();return result;}
 ReturnCode hitTest(Point p,int32_t=0) override {auto l=geom();return l.header.contains(p.x,p.y)||(showMenu.getValue()&&l.panel.contains(p.x,p.y))?ReturnCode::Ok:ReturnCode::Unhandled;}
 ReturnCode render(gmpi::drawing::api::IDeviceContext* dc) override {
  if(!dc||(!showHeader.getValue()&&!showMenu.getValue()))return ReturnCode::Ok;auto l=geom();SafeMenuGraphics g(dc);
  auto bg=g.CreateSolidColorBrush(tint(backgroundColor,0x17191e,dropdown::bounded(backgroundOpacity.getValue(),0,1,1)));
  auto edge=g.CreateSolidColorBrush(tint(borderColor,0x383c46));auto normal=g.CreateSolidColorBrush(tint(textColor,0xe1e5eb));auto disabled=g.CreateSolidColorBrush(tint(disabledColor,0x777b83));auto active=g.CreateSolidColorBrush(tint(selectedColor,0x34445b));auto over=g.CreateSolidColorBrush(tint(hoverColor,0x292e38));auto activeText=g.CreateSolidColorBrush(tint(selectedText,0xe1e5eb));auto head=g.CreateSolidColorBrush(headerHovered&&editable()?tint(hoverColor,0x292e38,headerAlpha(headerOpacity.getValue())):tint(headerColor,0x22262e,headerAlpha(headerOpacity.getValue())));auto headEdge=g.CreateSolidColorBrush(tint(borderColor,0x383c46,headerAlpha(headerBorderOpacity.getValue())));auto headText=g.CreateSolidColorBrush(tint(headerText,0xe1e5eb));auto arrow=g.CreateSolidColorBrush(tint(arrowColor,0x9ca9bb));auto tick=g.CreateSolidColorBrush(tint(checkColor,0x24d7f2));auto thumb=g.CreateSolidColorBrush(tint(scrollbarThumb,0x24d7f2));auto track=g.CreateSolidColorBrush(tint(scrollbarTrack,0x22262e));auto group=g.CreateSolidColorBrush(tint(groupColor,0x9ca9bb));auto line=g.CreateSolidColorBrush(tint(separatorColor,0x383c46));
  auto family=presetUtf8(fontFamily.getValue());if(family.empty())family="Arial";
  auto tf=g.menuFont(dropdown::bounded(fontSize.getValue(),6,100,13),family.c_str(),getGuiHost());
  if(static_cast<bool>(tf)){tf.setParagraphAlignment(ParagraphAlignment::Center);tf.setWordWrapping(WordWrapping::NoWrap);tf.setTextAlignment(centerText.getValue()?TextAlignment::Center:TextAlignment::Leading);}
  const int selected=selectedIndex();
  if(l.header.w>=4&&l.header.h>=4){auto b=l.header;auto outer=MenuRoundedRect(Rect(b.x+0.5f,b.y+0.5f,b.x+b.w-0.5f,b.y+b.h-0.5f),rr(b));if(headerAlpha(headerOpacity.getValue())>0)g.FillRoundedRectangle(outer,head);if(headerAlpha(headerBorderOpacity.getValue())>0)g.DrawRoundedRectangle(outer,headEdge);
   const float ax=b.x+b.w-12,ay=b.y+b.h/2;
   if(showArrow.getValue()&&b.w>=26&&b.h>=12){
    float dx=0,dy=1;switch(effectiveDirection()){case 1:dy=-1;break;case 2:dx=-1;dy=0;break;case 3:dx=1;dy=0;break;default:break;}
    if(showMenu.getValue()){dx=-dx;dy=-dy;}
    const float tx=ax+1.5f*dx,ty=ay+1.5f*dy,bx=ax-1.5f*dx,by=ay-1.5f*dy;
    g.DrawLine(bx-3*dy,by+3*dx,tx,ty,arrow,1.3f);g.DrawLine(tx,ty,bx+3*dy,by-3*dx,arrow,1.3f);
   }
   if(b.w>(showArrow.getValue()?34.f:14.f) )g.DrawTextU(selected>=0?label(entries[selected].name):std::string("Select"),tf,Rect(b.x+7,b.y,b.x+b.w-(showArrow.getValue()?24.f:7.f),b.y+b.h),editable()?headText:disabled,(int32_t)DrawTextOptions::Clip);
  }
  if(!showMenu.getValue()||l.panel.w<4||l.panel.h<4)return ReturnCode::Ok;
  auto b=l.panel;auto outer=MenuRoundedRect(Rect(b.x+0.5f,b.y+0.5f,b.x+b.w-0.5f,b.y+b.h-0.5f),rr(b));g.FillRoundedRectangle(outer,bg);g.DrawRoundedRectangle(outer,edge);
  if(l.rows<=0||l.cols<=0)return ReturnCode::Ok;
  g.PushAxisAlignedClip(rect(l.body));
  // Visit only visible entries, not the entire grid of potentially empty cells.
  const int minor=l.horizontal?l.rows:l.cols;
  const int start=l.offset*minor; const int64_t end64=static_cast<int64_t>(l.offset+l.capacity)*minor;
  const int end=static_cast<int>((std::min)(end64,static_cast<int64_t>(entries.size())));
  for(int i=start;i<end;++i){const int major=i/minor-l.offset, rem=i%minor;int c=l.horizontal?major:rem,r=l.horizontal?rem:major;
   if(c<0||c>=l.cols||r<0||r>=l.rows)continue;
   const auto& e=entries[i];dropdown::Box cell{l.body.x+c*l.col+1,l.body.y+r*l.row+1,l.col-2,l.row-2};if(cell.w<4||cell.h<4)continue;const bool sel=i==selected, enabled=editable()&&e.selectable();
   if(e.type==enum_entry_type::Separator&&e.name.empty()){g.DrawLine(cell.x+3,cell.y+cell.h/2,cell.x+cell.w-3,cell.y+cell.h/2,line,1.f);continue;}
   if(sel)g.FillRoundedRectangle(MenuRoundedRect(rect(cell),rr(cell,.5f)),active);else if(i==hovered&&enabled)g.FillRoundedRectangle(MenuRoundedRect(rect(cell),rr(cell,.5f)),over);
   const bool mark=sel&&showCheck.getValue()&&cell.w>=34&&cell.h>=12;
   const float left=cell.x+5,right=cell.x+cell.w-(mark?19:5);if(right>left)g.DrawTextU(label(e.name),tf,Rect(left,cell.y,right,cell.y+cell.h),e.type!=enum_entry_type::Normal?group:!enabled?disabled:sel?activeText:normal,(int32_t)DrawTextOptions::Clip);
   if(mark){float x=cell.x+cell.w-12,y=cell.y+cell.h/2;g.DrawLine(x-4,y,x-1,y+3,tick,1.4f);g.DrawLine(x-1,y+3,x+4,y-3,tick,1.4f);}
  }
  g.PopAxisAlignedClip();
  if(l.limit>0&&l.track.w>0&&l.track.h>0){auto t=l.track;g.FillRoundedRectangle(MenuRoundedRect(rect(t),3),track);if(l.horizontal){t.x+=l.thumbPos;t.w=l.thumb;}else{t.y+=l.thumbPos;t.h=l.thumb;}g.FillRoundedRectangle(MenuRoundedRect(rect(t),3),thumb);}
  return ReturnCode::Ok;
 }
 ReturnCode onPointerDown(Point p,int32_t flags) override {
  if(selecting||dragging)return ReturnCode::Ok;if(hitTest(p)!=ReturnCode::Ok)return ReturnCode::Unhandled;if(!(flags&static_cast<int32_t>(gmpi::api::PointerFlags::FirstButton))||!editable())return ReturnCode::Ok;auto l=geom();
  if(l.header.contains(p.x,p.y)){setOpen(!showMenu.getValue());return ReturnCode::Ok;}
  if(l.track.contains(p.x,p.y)&&l.limit>0){float pos=l.horizontal?p.x-l.track.x:p.y-l.track.y;grab=pos>=l.thumbPos&&pos<=l.thumbPos+l.thumb?pos-l.thumbPos:l.thumb*.5f;if(getGuiHost()&&tryCapture()==ReturnCode::Ok){dragging=true;dragTo(l,p);}return ReturnCode::Ok;}
  int i=l.hit(p.x,p.y);if(i<0||!entries[i].selectable())return ReturnCode::Ok;
  const int id=entries[i].id;const bool close=closeOnSelect.getValue()&&!keepOpen.getValue();selecting=true;choice=id;selecting=false;if(close)setOpen(false);else repaint();return ReturnCode::Ok;
 }
 ReturnCode onPointerMove(Point p,int32_t) override {auto l=geom();if(dragging){if(!getGuiHost()||!getCapture()){dragging=false;return ReturnCode::Unhandled;}dragTo(l,p);return ReturnCode::Ok;}bool hh=l.header.contains(p.x,p.y);int i=showMenu.getValue()?l.hit(p.x,p.y):-1;if(i!=hovered||hh!=headerHovered){hovered=i;headerHovered=hh;repaint();}return hitTest(p);}
 ReturnCode onPointerUp(Point p,int32_t) override {if(dragging){stopDrag();return ReturnCode::Ok;}return hitTest(p);}
 ReturnCode setHover(bool over) override {if(!over){clearHover();repaint();}return ReturnCode::Ok;}
 ReturnCode onMouseWheel(Point p,int32_t,int32_t delta) override {if(!showMenu.getValue()||!geom().panel.contains(p.x,p.y))return ReturnCode::Unhandled;if(!dragging&&editable())setOffset(offset+(delta<0?1:delta>0?-1:0));return ReturnCode::Ok;}
};
namespace { bool registered=Register<ModernDropdownGui>::withXml(R"XML(<Plugin id="Pandocrator Modern Dropdown GMPI16" name="Modern Dropdown (GMPI16)" category="Pandocrator GMPI16">
    <GUI graphicsApi="GmpiUi">
      <Pin id="0" name="Choice" datatype="int" default="0" />
      <Pin id="1" name="Item List" datatype="string" />
      <Pin id="2" name="Writeable" datatype="bool" default="1" />
      <Pin id="3" name="Greyed" datatype="bool" default="0" />
      <Pin id="4" name="Show Menu" datatype="bool" default="0" />
      <Pin id="5" name="Keep Open" datatype="bool" default="0" />
      <Pin id="6" name="Close On Select" datatype="bool" default="1" />
      <Pin id="7" name="Show Header" datatype="bool" default="1" />
      <Pin id="8" name="Layout Mode" datatype="float" default="0" />
      <Pin id="9" name="Max Rows" datatype="float" default="0" />
      <Pin id="10" name="Max Columns" datatype="float" default="0" />
      <Pin id="11" name="Row Height" datatype="float" default="28" />
      <Pin id="12" name="Column Width" datatype="float" default="180" />
      <Pin id="13" name="Font Size" datatype="float" default="13" />
      <Pin id="14" name="Corner Radius" datatype="float" default="8" />
      <Pin id="15" name="Opacity" datatype="float" default="1" />
      <Pin id="16" name="Background Opacity" datatype="float" default="1" />
      <Pin id="17" name="Header Height" datatype="float" default="28" />
      <Pin id="18" name="Header Width" datatype="float" default="0" />
      <Pin id="19" name="Background Color" datatype="string" default="17191E" />
      <Pin id="20" name="Border Color" datatype="string" default="383C46" />
      <Pin id="21" name="Text Color" datatype="string" default="E1E5EB" />
      <Pin id="22" name="Selected Color" datatype="string" default="34445B" />
      <Pin id="23" name="Hover Color" datatype="string" default="292E38" />
      <Pin id="24" name="Selected Text Color" datatype="string" default="E1E5EB" />
      <Pin id="25" name="Header Color" datatype="string" default="22262E" />
      <Pin id="26" name="Header Text Color" datatype="string" default="E1E5EB" />
      <Pin id="27" name="Arrow Color" datatype="string" default="9CA9BB" />
      <Pin id="28" name="Check Color" datatype="string" default="24D7F2" />
      <Pin id="29" name="Scrollbar Thumb Color" datatype="string" default="24D7F2" />
      <Pin id="30" name="Scrollbar Track Color" datatype="string" default="22262E" />
      <Pin id="31" name="Greyed Text Color" datatype="string" default="777B83" />
      <Pin id="32" name="Group Text Color" datatype="string" default="9CA9BB" />
      <Pin id="33" name="Separator Color" datatype="string" default="383C46" />
      <Pin id="34" name="Font Family" datatype="string" default="Arial" />
      <Pin id="35" name="Show Check" datatype="bool" default="1" />
      <Pin id="36" name="Hide Emoji" datatype="bool" default="1" />
      <Pin id="37" name="Center Text" datatype="bool" default="0" />
      <Pin id="38" name="Direction" datatype="float" default="0" />
      <Pin id="39" name="Header Opacity" datatype="float" default="1" />
      <Pin id="40" name="Header Border Opacity" datatype="float" default="1" />
      <Pin id="41" name="Menu Open" datatype="bool" direction="out" default="0" />
      <Pin id="42" name="Dismiss Request" datatype="bool" default="0" />
      <Pin id="43" name="Show Arrow" datatype="bool" default="1" />
    </GUI>
  </Plugin>
  )XML"); }

namespace { bool outsideLayerRegistered=Register<OutsideClickLayerGui>::withXml(R"XML(<Plugin id="Pandocrator Dropdown Outside Click Layer GMPI16" name="Dropdown Outside Click Layer (GMPI16)" category="Pandocrator GMPI16">
    <GUI graphicsApi="GmpiUi">
      <Pin id="0" name="Active" datatype="bool" default="0" />
      <Pin id="1" name="Dismiss" datatype="bool" direction="out" default="0" />
    </GUI>
  </Plugin>
)XML"); }
