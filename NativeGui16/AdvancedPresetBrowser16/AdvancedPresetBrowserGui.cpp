#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "MenuPins.h"
#include "MenuSize.h"

#include "SafeMenuGraphics.h"
#include "PresetRows.h"
#include "PresetLayout.h"
#include "PresetSidebar.h"
#include "PresetDisplay.h"
#include "PresetFolderIcon.h"
#include "PresetViewState.h"
#include "PresetListFacts.h"
#include "PresetDirection.h"
#include "MenuPins.h"

#include <algorithm>
#include <cstdint>
#include <cmath>
using namespace gmpi;


#include "OutsideClickLayer.h"

class AdvancedPresetBrowserGui : public MenuGraphicsBase {
 IntGuiPin choice;
 BoolGuiPin menuOpen, dismissRequest, showArrow;
 bool outsideReady=false, lastDismiss=false;
 void publishOpen(){if(outsideReady&&getHost())menuOpen=showBrowser.getValue();}
 void outsideDismiss(){
  const bool v=dismissRequest.getValue();
  const bool changed=v!=lastDismiss;lastDismiss=v;
  if(!outsideReady||!changed||!showBrowser.getValue()||selecting)return;
  showBrowser=false;visibilityChanged();
 }
 StringGuiPin items;
 BoolGuiPin writable, greyed;
 FloatGuiPin rowHeight, fontSize, radius, columnWidth;
 StringGuiPin bgColor, borderColor, textColor, categoryColor, selectedColor, hoverColor, headerColor;
 FloatGuiPin opacity, backgroundOpacity; BoolGuiPin prefixCategories;
 BoolGuiPin showBrowser, closeOnSelect;
 BoolGuiPin keepOpen; FloatGuiPin sidebarWidth;
 StringGuiPin factoryBg, subBg, userBg, factoryActive, subActive, userActive, factoryHover, subHover, userHover, factoryText, subText, userText, navActiveText, keepActive, keepInactive, scrollThumb, scrollTrack;
 BoolGuiPin hideEmoji; StringGuiPin greyedText;
 FloatGuiPin direction, headerMode, headerOpacity, headerBorderOpacity;
 FloatGuiPin headerWidth, headerHeight;
 StringGuiPin builtInHeaderColor;
 int effectiveDirection(){return numericSetting(direction.getValue(),3);}
 int effectiveHeaderMode(){return numericSetting(headerMode.getValue(),2);}
 bool headerHovered=false;
 PresetDirectionLayout geometry(){auto r=getRect();return presetDirectionLayout(getWidth(r),getHeight(r),effectiveHeaderMode(),effectiveDirection(),headerWidth.getValue(),headerHeight.getValue());}
 float panelWidth(){return geometry().panel.w;}
 float panelHeight(){return geometry().panel.h;}
 Point panelPoint(Point p){const auto b=geometry().panel;return {p.x-b.x,p.y-b.y};}
 bool headerHit(Point p){return effectiveHeaderMode()==1&&geometry().anchor.contains(p.x,p.y);}
 bool panelHit(Point p){return showBrowser.getValue()&&geometry().panel.contains(p.x,p.y);}
 void geometryChanged(){stopDrag();headerHovered=false;redraw();revealScroll();}

 std::wstring selectedKey=presetFactoryAllKey(), drawer; std::vector<PresetRow> navigation; std::vector<int> drawerLines; int navOffset=0;
 PresetViewState viewState; PresetListFacts listFacts; bool factoryExpanded=true;
 bool keepState=false, selecting=false, dragging=false, navDragging=false, revealPending=false; float dragGrab=0;
 Color tint(const std::wstring& value,uint32_t fallback,float alpha=1.0f) { auto v=value; if(!v.empty()&&v[0]==L'#')v.erase(0,1); uint32_t rgb=fallback; if(v.size()==6&&v.find_first_not_of(L"0123456789abcdefABCDEF")==std::wstring::npos)rgb=static_cast<uint32_t>(std::stoul(v,nullptr,16)); return colorFromHex(rgb,bounded(opacity.getValue(),0.0f,1.0f,1.0f)*alpha); }
 // Empty override inherits the existing theme pin (including user-supplied colors).
 std::wstring inheritColor(const StringGuiPin& overridePin,const StringGuiPin& basePin) { auto v=overridePin.getValue();return v.empty()?basePin.getValue():v; }
 std::string display(const std::wstring& label) { return presetUtf8(hideEmoji.getValue()?presetDisplayLabel(label):label); }
 static constexpr int keepHit=-2, initHit=-3, navBase=-100;
 int offset=0, hover=-1;
 std::vector<PresetRow> rows;
 static float bounded(float v,float lo,float hi,float fallback) { return std::isfinite(v) ? std::clamp(v,lo,hi) : fallback; }
 float rh() { return bounded(rowHeight.getValue(),16.0f,80.0f,28.0f); }
 float side() { return (std::min)(bounded(sidebarWidth.getValue(),60.0f,600.0f,140.0f),(std::max)(1.0f,panelWidth()*0.45f)); }
 float left() { return side()+12; }
 float bodyTop() { return 6; }
 float bodyBottom() { return (std::max)(bodyTop(),panelHeight()-24.0f); }
 int visible() { return (int)bounded((bodyBottom()-bodyTop())/rh(),1.0f,100000.0f,1.0f); }
 // Reserve a pinned row only when at least one category row also fits.
 float navTop() { return bodyBottom()-bodyTop()>=2.0f*rh()?bodyTop()+rh():bodyTop(); }
 int navVisible() { return (int)bounded((bodyBottom()-navTop())/rh(),0.0f,100000.0f,0.0f); }
 float cw() { return bounded(columnWidth.getValue(),80.0f,600.0f,180.0f); }
 int columnsVisible() { return (int)bounded((panelWidth()-6-left())/cw(),1.0f,100000.0f,1.0f); }
 float actualWidth() { return bounded((panelWidth()-6-left())/columnsVisible(),1.0f,10000000.0f,1.0f); }
 std::vector<PresetCell> cells;
 int navLimit() { return presetNavLimit((int)drawerLines.size(),navVisible()); }
 float navTrackHeight() { return (std::max)(0.0f,bodyBottom()-navTop()); }
 float navTrackX() { return left()-12.0f; }
 bool navBar() { return navLimit()>0&&navVisible()>0&&navTrackHeight()>12.0f; }
 float navRight() { return navBar()?navTrackX()-3.0f:left()-5.0f; }
 PresetScrollGeometry navGeometry() { return presetScrollGeometry(navTrackHeight(),(int)drawerLines.size(),navVisible(),navOffset); }
 void dragNavTo(float y) { const auto geo=navGeometry();const int next=presetDragOffset(y-navTop(),dragGrab,navTrackHeight(),geo.thumb,navLimit(),navOffset);if(next!=navOffset){revealPending=false;navOffset=next;hover=-1;if(getGuiHost())invalidateRect();} }
 void stopDrag() { const bool captured=dragging||navDragging;dragging=navDragging=false;if(captured&&getGuiHost()&&getCapture())releaseCapture(); }
 void refreshDrawer() { drawerLines=presetDrawerLines(navigation,drawer,factoryExpanded);navOffset=std::clamp(navOffset,0,navLimit()); }
 int maxOffset() { return (std::max)(0,(cells.empty()?0:cells.back().column+1)-columnsVisible()); }
 float trackWidth() { return (std::max)(0.0f,panelWidth()-6-left()); }
 float thumbWidth() { return maxOffset()>0?(std::min)(trackWidth(),(std::max)(12.0f,trackWidth()*columnsVisible()/(columnsVisible()+maxOffset()))):trackWidth(); }
 float thumbX() { return left()+(maxOffset()>0?(trackWidth()-thumbWidth())*offset/maxOffset():0); }
 void dragTo(float x) { float travel=trackWidth()-thumbWidth(); if(travel>0&&std::isfinite(x)) { const int next=(int)std::lround(std::clamp((x-left()-dragGrab)/travel,0.0f,1.0f)*maxOffset()); if(next!=offset){revealPending=false;offset=next;hover=-1;if(getGuiHost())invalidateRect();} } }
 void keepChanged() { if(!selecting)keepState=keepOpen.getValue(); redraw(); }
 void visibilityChanged() { if(selecting&&keepState&&!showBrowser.getValue()) return; if(!showBrowser.getValue())stopDrag(); redraw(); if(showBrowser.getValue())revealScroll(); publishOpen(); }
 void clampScroll() { cells=presetLayout(rows,visible()); int total=cells.empty()?0:cells.back().column+1; offset=std::clamp(offset,0,(std::max)(0,total-columnsVisible())); navOffset=std::clamp(navOffset,0,navLimit()); }
 void redraw() { clampScroll(); hover=-1; if(getGuiHost())invalidateRect(); }
 void revealScroll() {
  if(!revealPending || trackWidth()<16 || bodyBottom()<=bodyTop()) return;
  for(const auto& cell:cells) if(rows[cell.index].id==choice.getValue()){
   offset=presetRevealOffset(cell.column,offset,columnsVisible(),cells.back().column+1); break;
  }
  auto revealKey=selectedKey;
  const int selectedNav=presetFindNav(navigation,selectedKey);
  const int root=presetRootIndex(navigation,selectedNav);
  if(root>=0&&!presetDrawerExpanded(navigation[root],drawer,factoryExpanded))revealKey=navigation[root].key;
  for(int i=0;navVisible()>0&&i<(int)drawerLines.size();++i) if(navigation[drawerLines[i]].key==revealKey){navOffset=presetNavReveal(i,navOffset,(int)drawerLines.size(),navVisible());break;}
  revealPending=false;
 }
 void updateModel(bool follow) {
  const int id=choice.getValue();
  auto model=presetBrowserView(items.getValue(),selectedKey,prefixCategories.getValue(),follow&&listFacts.choiceIdentity?&id:nullptr,drawer,factoryExpanded,viewState.initialReveal());
  if(selectedKey!=model.selected){offset=0;revealPending=false;}
  selectedKey=std::move(model.selected);navigation=std::move(model.navigation);rows=std::move(model.content);
  drawer=presetResolveDrawer(navigation,drawer);
  refreshDrawer();
  if(!listFacts.choiceIdentity)revealPending=false;
  if(follow&&listFacts.choiceIdentity&&std::any_of(rows.begin(),rows.end(),[id](const PresetRow& p){return p.id==id;})){viewState.resolved();revealPending=true;}
  redraw();revealScroll();if(getGuiHost())invalidateRect();
 }
 void chooseNav(int n,float x) {
  if(n<0||n>=(int)navigation.size())return;
  const auto key=navigation[n].key;
  const bool root=presetRoot(navigation[n]);
  const bool arrow=root&&presetHasChildren(navigation,n)&&presetDrawerArrowHit(x,6.0f,navRight());
  if(arrow){
   // Only the right-hand zone changes drawer state; leave list and scroll alone.
   if(navigation[n].kind==1)factoryExpanded=!factoryExpanded;
   else drawer=presetToggleDrawer(navigation,drawer,n);
   refreshDrawer();redraw();
  }else{
   viewState.manualNavigation();revealPending=false;
   const auto target=root?presetAllKey(key):key;
   if(selectedKey!=target){selectedKey=target;offset=0;updateModel(false);}else redraw();
  }
  // Keep the clicked row visible after expanding/collapsing.
  for(int j=0;j<(int)drawerLines.size();++j)if(navigation[drawerLines[j]].key==key){navOffset=presetNavReveal(j,navOffset,(int)drawerLines.size(),navVisible());break;}
  if(getGuiHost())invalidateRect();
 }
 void observeHostChoice() {
  const int id=choice.getValue();viewState.observeChoice(id);
  listFacts=presetListFacts(items.getValue(),id);viewState.observeIdentity(listFacts.choiceIdentity);
 }
 void rebuild() { stopDrag();observeHostChoice();updateModel(!selecting&&viewState.needsReveal()); }
 void revealChoice() { observeHostChoice(); if(selecting)redraw(); else if(viewState.needsReveal())updateModel(true); else redraw(); }
 void selectPreset(int id) {
  // Refuse ambiguous/stale IDs instead of selecting the wrong sound.
  if(!getHost()||!presetListFacts(items.getValue(),id).choiceIdentity)return;
  const bool pinned=keepState;const bool close=closeOnSelect.getValue()&&!pinned;
  viewState.localChoice(id);viewState.observeIdentity(presetListFacts(items.getValue(),id).choiceIdentity);
  revealPending=false;selecting=true;choice=id;
  observeHostChoice();
  if(pinned){keepState=true;if(!keepOpen.getValue())keepOpen=true;if(!showBrowser.getValue())showBrowser=true;}
  else if(close)showBrowser=false;
  selecting=false;
  if(viewState.needsReveal())updateModel(true);else redraw();publishOpen();
 }
 void selectInit() {
  if(!listFacts.initId)return;
  const int id=*listFacts.initId;viewState.manualNavigation();selectedKey=presetFactoryAllKey();offset=0;
  updateModel(false);
  selectPreset(id);
  // The Init shortcut is intentionally separate from drawer expansion.
  revealPending=true;revealScroll();if(getGuiHost())invalidateRect();
 }
 void drawHeader(SafeMenuGraphics& g,const PresetBox& b){
  if(b.w<4||b.h<4)return;
  const bool enabled=writable.getValue()&&!greyed.getValue();
  auto brush=g.CreateSolidColorBrush(headerHovered&&enabled?tint(hoverColor.getValue(),0x292e38u,headerAlpha(headerOpacity.getValue())):tint(builtInHeaderColor.getValue(),0x22262eu,headerAlpha(headerOpacity.getValue())));
  auto edge=g.CreateSolidColorBrush(tint(borderColor.getValue(),0x383c46u,headerAlpha(headerBorderOpacity.getValue())));
  auto text=g.CreateSolidColorBrush(enabled?tint(textColor.getValue(),0xe1e5ebu):tint(greyedText.getValue(),0x777b83u));
  const float rad=bounded(radius.getValue(),0.f,(std::min)(b.w,b.h)*.5f,4.f);
  MenuRoundedRect r(b.x+.5f,b.y+.5f,b.x+b.w-.5f,b.y+b.h-.5f,rad);
  if(headerAlpha(headerOpacity.getValue())>0)g.FillRoundedRectangle(r,brush);if(headerAlpha(headerBorderOpacity.getValue())>0)g.DrawRoundedRectangle(r,edge);
  if(b.h<12)return;
  if(showArrow.getValue()&&b.w>=26){
  const float ax=b.x+b.w-12,ay=b.y+b.h*.5f;
  float dx=0,dy=1;switch(effectiveDirection()){case 1:dy=-1;break;case 2:dx=-1;dy=0;break;case 3:dx=1;dy=0;break;default:break;}
  if(showBrowser.getValue()){dx=-dx;dy=-dy;}
  auto arrow=g.CreateSolidColorBrush(tint(categoryColor.getValue(),0x9ca9bbu));
  if(static_cast<bool>(arrow)){
  g.DrawLine(ax-1.5f*dx-3*dy,ay-1.5f*dy+3*dx,ax+1.5f*dx,ay+1.5f*dy,arrow,1.3f);
  g.DrawLine(ax+1.5f*dx,ay+1.5f*dy,ax-1.5f*dx+3*dy,ay-1.5f*dy-3*dx,arrow,1.3f);
  }
  }
  if(b.w>(showArrow.getValue()?34.f:14.f)){auto tf=g.menuFont(bounded(fontSize.getValue(),8.f,36.f,13.f),"Arial",getGuiHost());if(static_cast<bool>(tf)){tf.setParagraphAlignment(ParagraphAlignment::Center);tf.setWordWrapping(WordWrapping::NoWrap);g.DrawTextU(display(listFacts.choiceName.value_or(L"Presets")),tf,Rect(b.x+7,b.y,b.x+b.w-(showArrow.getValue()?24.f:7.f),b.y+b.h),text,(int32_t)DrawTextOptions::Clip);}}
 }
 int hit(Point p) {
  if(!std::isfinite(p.x)||!std::isfinite(p.y)||trackWidth()<16||bodyBottom()<=bodyTop()||p.x<6||p.x>=panelWidth()-6||p.y<6||p.y>=panelHeight()-6) return -1;
  if(p.y>=bodyBottom()) return p.x<left()?keepHit:-1;
  if(p.x<left()) { if(p.y<navTop())return p.x<navRight()?initHit:-1; int y=(int)((p.y-navTop())/rh()); if(p.x>=navRight())return -1; int index=y+navOffset;return y>=0&&y<navVisible()&&index>=0&&index<(int)drawerLines.size()?navBase-drawerLines[index]:-1; }
  int c=(int)((p.x-left())/actualWidth())+offset, y=(int)((p.y-bodyTop())/rh()); if(y>=visible()||y<0) return -1;
  for(const auto& cell:cells) if(cell.column==c&&cell.row==y) return cell.index; return -1;
 }

public:
 AdvancedPresetBrowserGui() {
  initializePin(0,choice,&AdvancedPresetBrowserGui::revealChoice);
  initializePin(1,items,&AdvancedPresetBrowserGui::rebuild);
  initializePin(2,writable); initializePin(3,greyed,&AdvancedPresetBrowserGui::redraw);
  initializePin(4,rowHeight,&AdvancedPresetBrowserGui::redraw);
  initializePin(5,fontSize,&AdvancedPresetBrowserGui::redraw);
  initializePin(6,radius,&AdvancedPresetBrowserGui::redraw);
  initializePin(7,columnWidth,&AdvancedPresetBrowserGui::redraw);
  initializePin(8,bgColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(9,borderColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(10,textColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(11,categoryColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(12,selectedColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(13,hoverColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(14,headerColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(15,opacity,&AdvancedPresetBrowserGui::redraw);
  initializePin(16,backgroundOpacity,&AdvancedPresetBrowserGui::redraw);
  initializePin(17,prefixCategories,&AdvancedPresetBrowserGui::rebuild);
  initializePin(18,showBrowser,&AdvancedPresetBrowserGui::visibilityChanged);
  initializePin(19,closeOnSelect);
  initializePin(20,keepOpen,&AdvancedPresetBrowserGui::keepChanged);
  initializePin(21,sidebarWidth,&AdvancedPresetBrowserGui::redraw);
  initializePin(22,factoryBg,&AdvancedPresetBrowserGui::redraw);
  initializePin(23,subBg,&AdvancedPresetBrowserGui::redraw);
  initializePin(24,userBg,&AdvancedPresetBrowserGui::redraw);
  initializePin(25,factoryActive,&AdvancedPresetBrowserGui::redraw);
  initializePin(26,subActive,&AdvancedPresetBrowserGui::redraw);
  initializePin(27,userActive,&AdvancedPresetBrowserGui::redraw);
  initializePin(28,factoryHover,&AdvancedPresetBrowserGui::redraw);
  initializePin(29,subHover,&AdvancedPresetBrowserGui::redraw);
  initializePin(30,userHover,&AdvancedPresetBrowserGui::redraw);
  initializePin(31,factoryText,&AdvancedPresetBrowserGui::redraw);
  initializePin(32,subText,&AdvancedPresetBrowserGui::redraw);
  initializePin(33,userText,&AdvancedPresetBrowserGui::redraw);
  initializePin(34,navActiveText,&AdvancedPresetBrowserGui::redraw);
  initializePin(35,keepActive,&AdvancedPresetBrowserGui::redraw);
  initializePin(36,keepInactive,&AdvancedPresetBrowserGui::redraw);
  initializePin(37,scrollThumb,&AdvancedPresetBrowserGui::redraw);
  initializePin(38,scrollTrack,&AdvancedPresetBrowserGui::redraw);
  initializePin(39,hideEmoji,&AdvancedPresetBrowserGui::redraw);
  initializePin(40,greyedText,&AdvancedPresetBrowserGui::redraw);
  initializePin(41,direction,&AdvancedPresetBrowserGui::geometryChanged);
  initializePin(42,headerMode,&AdvancedPresetBrowserGui::geometryChanged);
  initializePin(43,headerWidth,&AdvancedPresetBrowserGui::geometryChanged);
  initializePin(44,headerHeight,&AdvancedPresetBrowserGui::geometryChanged);
  initializePin(45,headerOpacity,&AdvancedPresetBrowserGui::redraw);
  initializePin(46,headerBorderOpacity,&AdvancedPresetBrowserGui::redraw);
  initializePin(47,builtInHeaderColor,&AdvancedPresetBrowserGui::redraw);
  initializePin(48,menuOpen);
  initializePin(49,dismissRequest,&AdvancedPresetBrowserGui::outsideDismiss);
  initializePin(50,showArrow,&AdvancedPresetBrowserGui::redraw);
  // XML defaults, even before the host sends initial pin updates.
  { const bool v=true; setDefault(2,sizeof(v),&v); }
  { const float v=28.0f; setDefault(4,sizeof(v),&v); }
  { const float v=13.0f; setDefault(5,sizeof(v),&v); }
  { const float v=8.0f; setDefault(6,sizeof(v),&v); }
  { const float v=180.0f; setDefault(7,sizeof(v),&v); }
  { const char v[]="17191E"; setDefault(8,sizeof(v)-1,v); }
  { const char v[]="383C46"; setDefault(9,sizeof(v)-1,v); }
  { const char v[]="E1E5EB"; setDefault(10,sizeof(v)-1,v); }
  { const char v[]="9CA9BB"; setDefault(11,sizeof(v)-1,v); }
  { const char v[]="34445B"; setDefault(12,sizeof(v)-1,v); }
  { const char v[]="292E38"; setDefault(13,sizeof(v)-1,v); }
  { const char v[]="22262E"; setDefault(14,sizeof(v)-1,v); }
  { const float v=1.0f; setDefault(15,sizeof(v),&v); }
  { const float v=1.0f; setDefault(16,sizeof(v),&v); }
  { const bool v=true; setDefault(19,sizeof(v),&v); }
  { const float v=140.0f; setDefault(21,sizeof(v),&v); }
  { const char v[]="1B1E24"; setDefault(23,sizeof(v)-1,v); }
  { const char v[]="303640"; setDefault(24,sizeof(v)-1,v); }
  { const char v[]="24D7F2"; setDefault(35,sizeof(v)-1,v); }
  { const char v[]="24D7F2"; setDefault(37,sizeof(v)-1,v); }
  { const bool v=true; setDefault(39,sizeof(v),&v); }
  { const char v[]="777B83"; setDefault(40,sizeof(v)-1,v); }
  { const float v=1.0f; setDefault(42,sizeof(v),&v); }
  { const float v=28.0f; setDefault(44,sizeof(v),&v); }
  { const float v=1.0f; setDefault(45,sizeof(v),&v); }
  { const float v=1.0f; setDefault(46,sizeof(v),&v); }
  { const char v[]="22262E"; setDefault(47,sizeof(v)-1,v); }
  { const bool v=true; setDefault(50,sizeof(v),&v); }
  rows.clear();
 }
 ReturnCode initialize() override {
  const auto result=MenuGraphicsBase::initialize();
  if(result==ReturnCode::Ok){rebuild();lastDismiss=dismissRequest.getValue();outsideReady=true;if(getHost()){if(menuOpen.getValue()==showBrowser.getValue())menuOpen.sendPinUpdate();else publishOpen();}if(getGuiHost())invalidateRect();}
  return result;
 }
 ReturnCode measure(const Size* available,Size* out) override {
  if(!available||!out)return ReturnCode::Fail;
  *out=Size{menu_size::axis(available->width),menu_size::axis(available->height)};
  return ReturnCode::Ok;
 }
 ReturnCode arrange(const Rect* r) override { stopDrag(); auto result=MenuGraphicsBase::arrange(r); clampScroll(); revealScroll(); hover=-1; if(getGuiHost())invalidateRect(); return result; }
 ReturnCode hitTest(Point p,int32_t=0) override { return headerHit(p)||panelHit(p)?ReturnCode::Ok:ReturnCode::Unhandled; }
 ReturnCode render(gmpi::drawing::api::IDeviceContext* dc) override {
  if(!dc) return ReturnCode::Ok;
  const auto layout=geometry(); SafeMenuGraphics g(dc);
  if(effectiveHeaderMode()==1)drawHeader(g,layout.anchor);
  if(!showBrowser.getValue())return ReturnCode::Ok;
  const float w=layout.panel.w,h=layout.panel.h; if(w<16||h<16) return ReturnCode::Ok;
  // Compose in SDK row-vector order: panel translation, then host transform.
  // Restore even on the early return for a very small panel.
  struct RestoreTransform { SafeMenuGraphics& g; Matrix3x2 original; bool changed; ~RestoreTransform(){if(changed)g.SetTransform(original);} } restore{g,(layout.panel.x!=0||layout.panel.y!=0)?g.GetTransform():Matrix3x2{},layout.panel.x!=0||layout.panel.y!=0};
  if(restore.changed)g.SetTransform(makeTranslation(layout.panel.x,layout.panel.y)*restore.original);
  auto bg=g.CreateSolidColorBrush(tint(bgColor.getValue(),0x17191eu,bounded(backgroundOpacity.getValue(),0.0f,1.0f,1.0f))); auto border=g.CreateSolidColorBrush(tint(borderColor.getValue(),0x383c46u));
  auto normal=g.CreateSolidColorBrush(tint(greyed.getValue()?greyedText.getValue():textColor.getValue(),greyed.getValue()?0x777b83u:0xe1e5ebu)); auto muted=g.CreateSolidColorBrush(tint(categoryColor.getValue(),0x9ca9bbu));
  auto active=g.CreateSolidColorBrush(tint(selectedColor.getValue(),0x34445bu)); auto hoverBrush=g.CreateSolidColorBrush(tint(hoverColor.getValue(),0x292e38u)); auto header=g.CreateSolidColorBrush(tint(headerColor.getValue(),0x22262eu));
  float rad=bounded(radius.getValue(),0.0f,0.5f*(std::min)(w,h),4.0f);
  MenuRoundedRect outer(0.5f,0.5f,w-0.5f,h-0.5f,rad); g.FillRoundedRectangle(outer,bg); g.DrawRoundedRectangle(outer,border);
  if(bodyBottom()<=bodyTop()||w<=left()+16)return ReturnCode::Ok;
  auto tf=g.menuFont(bounded(fontSize.getValue(),8.0f,36.0f,13.0f),"Arial",getGuiHost()); if(static_cast<bool>(tf)){tf.setParagraphAlignment(ParagraphAlignment::Center);tf.setWordWrapping(WordWrapping::NoWrap); }
  auto footerFormat=g.menuFont(bounded(fontSize.getValue()*0.8f,8.0f,28.0f,11.0f),"Arial",getGuiHost()); if(static_cast<bool>(footerFormat)){footerFormat.setParagraphAlignment(ParagraphAlignment::Center);footerFormat.setWordWrapping(WordWrapping::NoWrap); }
    auto keepOn=g.CreateSolidColorBrush(tint(keepActive.getValue(),0x24d7f2u));
  auto keepOff=g.CreateSolidColorBrush(tint(inheritColor(keepInactive,categoryColor),0x9ca9bbu));
  auto thumb=g.CreateSolidColorBrush(tint(scrollThumb.getValue(),0x24d7f2u));
  auto track=g.CreateSolidColorBrush(tint(inheritColor(scrollTrack,headerColor),0x22262eu));
  g.PushAxisAlignedClip(Rect(6,6,w-6,h-6));
  g.DrawTextU("Keep Open",footerFormat,Rect(12,bodyBottom(),left()-3,h-6),keepState?keepOn:keepOff,(int32_t)DrawTextOptions::Clip);
  if(maxOffset()>0&&trackWidth()>0){g.FillRectangle(Rect(left(),h-13,w-6,h-7),track);g.FillRectangle(Rect(thumbX(),h-13,thumbX()+thumbWidth(),h-7),thumb);}
  g.PopAxisAlignedClip();
  if(bodyBottom()<=bodyTop()||w<=left()+16) return ReturnCode::Ok;
  g.PushAxisAlignedClip(Rect(6,bodyTop(),left()-3,bodyBottom()));
  // Pinned Init shortcut, independent of the scrolling category list.
  if(navTop()>bodyTop()){
   const bool enabled=listFacts.initId.has_value()&&!greyed.getValue()&&writable.getValue();
   const bool current=enabled&&listFacts.choiceIdentity&&*listFacts.initId==choice.getValue();
   auto initBrush=g.CreateSolidColorBrush(current?tint(inheritColor(factoryActive,selectedColor),0x34445bu):enabled&&hover==initHit?tint(inheritColor(factoryHover,hoverColor),0x292e38u):tint(inheritColor(factoryBg,headerColor),0x22262eu));
   auto initText=g.CreateSolidColorBrush(!enabled?tint(greyedText.getValue(),0x777b83u):current?tint(inheritColor(navActiveText,textColor),0xe1e5ebu):tint(inheritColor(factoryText,categoryColor),0x9ca9bbu));
   const float bottom=navTop()-2.0f;
   if(static_cast<bool>(initBrush)&&static_cast<bool>(initText)&&bottom>bodyTop()&&navRight()>6.0f){g.FillRoundedRectangle(MenuRoundedRect(Rect(6,bodyTop(),navRight(),bottom),4),initBrush);
    if(navRight()>16.0f)g.DrawTextU("Init",tf,Rect(14,bodyTop(),navRight()-2,bottom),initText,(int32_t)DrawTextOptions::Clip);}
  }
  auto drawNav=[&](int i,int line){
   if(i<0||i>=(int)navigation.size()||line<0||line>=navVisible())return;
   const auto& n=navigation[i]; float y=navTop()+line*rh(); Rect r(6,y,navRight(),y+rh()-2); MenuRoundedRect rr(r,4);
   const bool collapsedRoot=presetRoot(n)&&!presetDrawerExpanded(n,drawer,factoryExpanded);
   const auto contentKey=presetContentKey(selectedKey);
   const bool chosen=n.key==selectedKey||(collapsedRoot&&contentKey.compare(0,n.key.size(),n.key)==0), over=hover==navBase-i;
   const auto& bgPin=n.kind==1?factoryBg:(n.kind==2||n.kind==4)?userBg:subBg;
   const auto& activePin=n.kind==1?factoryActive:(n.kind==2||n.kind==4)?userActive:subActive;
   const auto& hoverPin=n.kind==1?factoryHover:(n.kind==2||n.kind==4)?userHover:subHover;
   const auto& txtPin=n.kind==1?factoryText:(n.kind==2||n.kind==4)?userText:subText;
   auto navBrush=g.CreateSolidColorBrush(chosen?tint(inheritColor(activePin,selectedColor),0x34445bu):over?tint(inheritColor(hoverPin,hoverColor),0x292e38u):tint(inheritColor(bgPin,headerColor),0x22262eu));
   auto navText=g.CreateSolidColorBrush(greyed.getValue()?tint(greyedText.getValue(),0x777b83u):chosen?tint(inheritColor(navActiveText,textColor),0xe1e5ebu):tint(inheritColor(txtPin,categoryColor),0x9ca9bbu));
   g.FillRoundedRectangle(rr,navBrush);
   const float iconSize=presetFolderSize(bounded(fontSize.getValue(),8.0f,36.0f,13.0f),rh(),getWidth(r));
   const float iconSpace=iconSize>0.0f?iconSize+6.0f:0.0f;
   const bool hasChildren=presetRoot(n)&&presetHasChildren(navigation,i);
   const float split=presetDrawerSplit(6.0f,navRight());
   const float textRight=hasChildren?split-2.0f:navRight()-2.0f;
   float indent=8.0f;
   if(presetHasFolderIcon(n.kind)&&iconSize>0.0f){
    const float ix=14.0f, iy=y+(rh()-2.0f-iconSize)*0.5f;
    const float stroke=std::clamp(iconSize*0.09f,1.0f,1.6f);
    for(size_t j=1;j<presetFolderOutline.size();++j){
     const auto a=presetFolderOutline[j-1], b=presetFolderOutline[j];
     g.DrawLine(ix+a.x*iconSize,iy+a.y*iconSize,ix+b.x*iconSize,iy+b.y*iconSize,navText,stroke);
    }
    indent+=iconSpace;
   } else if(n.kind==3){
    // Align descendants beneath the root label; keep narrow sidebars usable.
    indent+=iconSpace+(std::min)(n.depth,4)*8.0f;
   }
   const float textLeft=(std::min)(6.0f+indent,(std::max)(14.0f,textRight-12.0f));
   if(textLeft<textRight)g.DrawTextU(display(n.name),tf,Rect(textLeft,y,textRight,y+rh()-2),navText,(int32_t)DrawTextOptions::Clip);
   if(hasChildren&&getWidth(r)>28.0f){const float cx=(split+navRight())*0.5f,cy=y+(rh()-2.0f)*0.5f;
    if(presetDrawerExpanded(n,drawer,factoryExpanded)){g.DrawLine(cx-3,cy-2,cx,cy+1,navText,1.2f);g.DrawLine(cx,cy+1,cx+3,cy-2,navText,1.2f);}
    else{g.DrawLine(cx-1,cy-3,cx+2,cy,navText,1.2f);g.DrawLine(cx+2,cy,cx-1,cy+3,navText,1.2f);}}

  };
  for(int j=0;j<navVisible()&&j+navOffset<(int)drawerLines.size();++j)drawNav(drawerLines[j+navOffset],j);
  if(navBar()){const auto geo=navGeometry();float x=navTrackX(),y=navTop()+geo.position;g.FillRoundedRectangle(MenuRoundedRect(Rect(x,navTop(),x+6,bodyBottom()),3),track);g.FillRoundedRectangle(MenuRoundedRect(Rect(x,y,x+6,y+geo.thumb),3),thumb);}
  g.PopAxisAlignedClip();
  g.PushAxisAlignedClip(Rect(left(),bodyTop(),w-6,bodyBottom()));
  for(const auto& cell:cells) {
   int col=cell.column-offset; if(col<0||col>=columnsVisible()) continue;
   int i=cell.index; if(i<0||i>=(int)rows.size())continue; auto& row=rows[i]; float y=bodyTop()+cell.row*rh(), x=left()+col*actualWidth();
   Rect rr(x+2,y,x+actualWidth()-2,y+rh()-2); MenuRoundedRect round(rr,4);
   bool selected=row.kind==0 && listFacts.choiceIdentity && row.id==choice.getValue();
   if(selected) g.FillRoundedRectangle(round,active); else if(i==hover) g.FillRoundedRectangle(round,hoverBrush); else if(row.kind) g.FillRoundedRectangle(round,header);
   std::wstring label=row.name;
   if(row.kind) label=(row.open?L"v  ":L">  ")+label;
   g.DrawTextU(display(label),tf,Rect(x+8.0f,y,x+actualWidth()-8,y+rh()-2),row.kind?muted:normal,(int32_t)DrawTextOptions::Clip);
  }
  g.PopAxisAlignedClip(); return ReturnCode::Ok;
 }
 ReturnCode onPointerMove(Point p,int32_t) override { if(dragging||navDragging){if(!getGuiHost()||!getCapture()){dragging=navDragging=false;return ReturnCode::Unhandled;}p=panelPoint(p);if(navDragging)dragNavTo(p.y);else dragTo(p.x);return ReturnCode::Ok;} const bool hh=headerHit(p),ph=panelHit(p);int i=ph?hit(panelPoint(p)):-1;if(i!=hover||hh!=headerHovered){hover=i;headerHovered=hh;if(getGuiHost())invalidateRect();}return hh||ph?ReturnCode::Ok:ReturnCode::Unhandled; }
 ReturnCode onPointerDown(Point p,int32_t flags) override { if(selecting||dragging||navDragging)return ReturnCode::Ok; if(hitTest(p)!=ReturnCode::Ok)return ReturnCode::Unhandled; if(!(flags&static_cast<int32_t>(gmpi::api::PointerFlags::FirstButton))||!writable.getValue()||greyed.getValue()) return ReturnCode::Ok; if(headerHit(p)){showBrowser=!showBrowser.getValue();visibilityChanged();return ReturnCode::Ok;} p=panelPoint(p); if(navBar()&&std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=navTrackX()-2&&p.x<=left()-3&&p.y>=navTop()&&p.y<bodyBottom()){const auto geo=navGeometry();const float y=navTop()+geo.position;dragGrab=p.y>=y&&p.y<=y+geo.thumb?p.y-y:geo.thumb*0.5f;if(getGuiHost()&&tryCapture()==ReturnCode::Ok){navDragging=true;dragNavTo(p.y);}return ReturnCode::Ok;} if(std::isfinite(p.x)&&std::isfinite(p.y)&&p.y>=panelHeight()-24&&p.y<panelHeight()&&p.x>=left()&&p.x<=panelWidth()-6&&maxOffset()>0){float tx=thumbX(); dragGrab=p.x>=tx&&p.x<=tx+thumbWidth()?p.x-tx:thumbWidth()*0.5f; if(getGuiHost()&&tryCapture()==ReturnCode::Ok){dragging=true;dragTo(p.x);}return ReturnCode::Ok;} int i=hit(p); if(i==keepHit){ keepState=!keepState; keepOpen=keepState; redraw(); return ReturnCode::Ok; } if(i==initHit){selectInit();return ReturnCode::Ok;} if(i<=navBase){int n=navBase-i; chooseNav(n,p.x); return ReturnCode::Ok;} if(i<0||i>=(int)rows.size()||rows[i].kind!=0) return ReturnCode::Ok; const int id=rows[i].id;selectPreset(id);return ReturnCode::Ok; }
 ReturnCode setHover(bool over) override { if(!over&&(hover!=-1||headerHovered)){hover=-1;headerHovered=false;if(getGuiHost())invalidateRect();} return ReturnCode::Ok; }
 ReturnCode onPointerUp(Point p,int32_t) override { if(dragging||navDragging){stopDrag();return ReturnCode::Ok;} return hitTest(p); }
 ReturnCode onMouseWheel(Point p,int32_t,int32_t delta) override { if(!panelHit(p))return ReturnCode::Unhandled; if(dragging||navDragging||!std::isfinite(p.x))return ReturnCode::Ok; p=panelPoint(p);revealPending=false;int step=delta>0?-1:delta<0?1:0; if(p.x<left())navOffset=std::clamp(navOffset+step,0,navLimit());else offset=std::clamp(offset+step,0,maxOffset());hover=-1;if(getGuiHost())invalidateRect(); return ReturnCode::Ok; }

};
namespace { bool registered=Register<AdvancedPresetBrowserGui>::withXml(R"XML(<Plugin id="Pandocrator Advanced Preset Browser GMPI16" name="Advanced Preset Browser (GMPI16)" category="Pandocrator GMPI16">
    <GUI graphicsApi="GmpiUi">
      <Pin id="0" name="Choice" datatype="int" />
      <Pin id="1" name="Item List" datatype="string" />
      <Pin id="2" name="Writeable" datatype="bool" default="1" />
      <Pin id="3" name="Greyed" datatype="bool" default="0" />
      <Pin id="4" name="Row Height" datatype="float" default="28" />
      <Pin id="5" name="Font Size" datatype="float" default="13" />
      <Pin id="6" name="Corner Radius" datatype="float" default="8" />
      <Pin id="7" name="Column Width" datatype="float" default="180" />
      <Pin id="8" name="Background Color" datatype="string" default="17191E" />
      <Pin id="9" name="Border Color" datatype="string" default="383C46" />
      <Pin id="10" name="Text Color" datatype="string" default="E1E5EB" />
      <Pin id="11" name="Category Text Color" datatype="string" default="9CA9BB" />
      <Pin id="12" name="Selected Color" datatype="string" default="34445B" />
      <Pin id="13" name="Hover Color" datatype="string" default="292E38" />
      <Pin id="14" name="Category Background" datatype="string" default="22262E" />
      <Pin id="15" name="Opacity" datatype="float" default="1" />
      <Pin id="16" name="Background Opacity" datatype="float" default="1" />
      <Pin id="17" name="Prefix Categories" datatype="bool" default="0" />
      <Pin id="18" name="Show Browser" datatype="bool" default="0" />
      <Pin id="19" name="Close On Select" datatype="bool" default="1" />
      <Pin id="20" name="Keep Open" datatype="bool" default="0" />
      <Pin id="21" name="Sidebar Width" datatype="float" default="140" />
      <Pin id="22" name="Factory Button Color" datatype="string" />
      <Pin id="23" name="Subcategory Button Color" datatype="string" default="1B1E24" />
      <Pin id="24" name="User Button Color" datatype="string" default="303640" />
      <Pin id="25" name="Factory Selected Color" datatype="string" />
      <Pin id="26" name="Subcategory Selected Color" datatype="string" />
      <Pin id="27" name="User Selected Color" datatype="string" />
      <Pin id="28" name="Factory Hover Color" datatype="string" />
      <Pin id="29" name="Subcategory Hover Color" datatype="string" />
      <Pin id="30" name="User Hover Color" datatype="string" />
      <Pin id="31" name="Factory Text Color" datatype="string" />
      <Pin id="32" name="Subcategory Text Color" datatype="string" />
      <Pin id="33" name="User Text Color" datatype="string" />
      <Pin id="34" name="Sidebar Selected Text Color" datatype="string" />
      <Pin id="35" name="Keep Open Active Color" datatype="string" default="24D7F2" />
      <Pin id="36" name="Keep Open Inactive Color" datatype="string" />
      <Pin id="37" name="Scrollbar Thumb Color" datatype="string" default="24D7F2" />
      <Pin id="38" name="Scrollbar Track Color" datatype="string" />
      <Pin id="39" name="Hide Emoji" datatype="bool" default="1" />
      <Pin id="40" name="Greyed Text Color" datatype="string" default="777B83" />
      <Pin id="41" name="Direction" datatype="float" default="0" />
      <Pin id="42" name="Header Mode" datatype="float" default="1" />
      <Pin id="43" name="Header Width" datatype="float" default="0" />
      <Pin id="44" name="Header Height" datatype="float" default="28" />
      <Pin id="45" name="Header Opacity" datatype="float" default="1" />
      <Pin id="46" name="Header Border Opacity" datatype="float" default="1" />
      <Pin id="47" name="Header Color" datatype="string" default="22262E" />
      <Pin id="48" name="Menu Open" datatype="bool" direction="out" default="0" />
      <Pin id="49" name="Dismiss Request" datatype="bool" default="0" />
      <Pin id="50" name="Show Arrow" datatype="bool" default="1" />
    </GUI>
  </Plugin>
  )XML"); }

// Separate GUI-only state bridge. No host parameter, DSP or preset state.
class PresetBrowserToggleGui : public MenuInvisibleBase {
 FloatGuiPin animation; BoolGuiPin value, mouseDown;
 bool syncing=false, ready=false, pressArmed=false, lastMouseDown=false;
 // A complete press/release toggles once, matching Increment3. Initial
 // Mouse Down notifications are not a click; wait for a fresh press.
 void fromMouseDown(){
  if(!ready||syncing)return;
  const bool down=mouseDown.getValue();
  if(down==lastMouseDown)return;
  lastMouseDown=down;
  if(down){pressArmed=true;return;}
  if(!pressArmed)return;
  pressArmed=false;
  syncing=true;
  value=!value.getValue();
  animation=value.getValue()?1.f:0.f;
  syncing=false;
 }
 void fromAnimation(){if(!ready||syncing)return;syncing=true;const bool on=std::isfinite(animation.getValue())&&animation.getValue()>=0.5f;value=on;animation=value.getValue()?1.f:0.f;syncing=false;}
 void fromValue(){if(!ready||syncing)return;syncing=true;animation=value.getValue()?1.f:0.f;syncing=false;}
public:
 PresetBrowserToggleGui(){initializePin(0,animation,&PresetBrowserToggleGui::fromAnimation);initializePin(1,value,&PresetBrowserToggleGui::fromValue);initializePin(2,mouseDown,&PresetBrowserToggleGui::fromMouseDown);}
 ReturnCode initialize() override {
  const auto result=MenuInvisibleBase::initialize();
  if(result!=ReturnCode::Ok)return result;
  // The host connects GUI pins before initialize(). Never treat initial
  // values as a user click. Publish OFF even if the cached value is zero.
  syncing=true;pressArmed=false;lastMouseDown=mouseDown.getValue();
  if(value.getValue())value=false;else value.sendPinUpdate();
  if(animation.getValue()!=0.f)animation=0.f;else animation.sendPinUpdate();
  syncing=false;ready=true;
  return result;
 }
};
namespace { bool toggleRegistered=Register<PresetBrowserToggleGui>::withXml(R"XML(<Plugin id="Pandocrator Preset Browser Toggle GMPI16" name="Preset Browser Toggle (GMPI16)" category="Pandocrator GMPI16">
    <GUI>
      <Pin id="0" name="Animation Position" datatype="float" direction="out" default="0" />
      <Pin id="1" name="Value" datatype="bool" direction="out" default="0" />
      <Pin id="2" name="Mouse Down" datatype="bool" default="0" />
    </GUI>
  </Plugin>
  )XML"); }

namespace { bool outsideLayerRegistered=Register<OutsideClickLayerGui>::withXml(R"XML(<Plugin id="Pandocrator Preset Browser Outside Click Layer GMPI16" name="Preset Browser Outside Click Layer (GMPI16)" category="Pandocrator GMPI16">
    <GUI graphicsApi="GmpiUi">
      <Pin id="0" name="Active" datatype="bool" default="0" />
      <Pin id="1" name="Dismiss" datatype="bool" direction="out" default="0" />
    </GUI>
  </Plugin>
)XML"); }
