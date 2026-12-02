#include "helpers/GmpiPluginEditor.h"
#include "Drawing.h"
using namespace gmpi;
using namespace gmpi::drawing;
using namespace gmpi::editor;
class GuiDiagnostic : public PluginEditor {
public:
 ReturnCode render(gmpi::drawing::api::IDeviceContext* dc) override {
  if(!dc)return ReturnCode::Fail;
  Graphics g(dc);
  const float w=getWidth(bounds),h=getHeight(bounds);
  auto bg=g.createSolidColorBrush(0x197e86);auto fg=g.createSolidColorBrush(0xffffff);
  if(bg&&w>0&&h>0)g.fillRectangle(Rect{0,0,w,h},bg);
  if(fg&&w>8&&h>8){g.drawLine(4,4,w-4,h-4,fg,2);g.drawLine(w-4,4,4,h-4,fg,2);}
  return ReturnCode::Ok;
 }
};
namespace {bool registered=Register<GuiDiagnostic>::withXml(R"XML(<Plugin id="Pandocrator GUI Diagnostic GMPI16" name="GUI Diagnostic (GMPI16)" category="Pandocrator GMPI16"><GUI graphicsApi="GmpiUi"/></Plugin>)XML");}
