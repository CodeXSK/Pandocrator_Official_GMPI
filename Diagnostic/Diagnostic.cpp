#include "Processor.h"
using namespace gmpi;
struct Diagnostic final : Processor {
 AudioInPin in; AudioOutPin out; AudioOutPin inverted; FloatInPin gain;
 Diagnostic(){setSubProcess(&Diagnostic::run);}
 void onGraphStart() override { Processor::onGraphStart(); out.setStreaming(true); inverted.setStreaming(true); setSleep(false); }
 void onSetPins() override {out.setStreaming(true); inverted.setStreaming(true); setSleep(false);}
 void run(int n){auto x=getBuffer(in);auto y=getBuffer(out);auto z=getBuffer(inverted);const float g=gain; for(int i=0;i<n;++i){const float v=x[i]*g;y[i]=v;z[i]=-v;}}
};
namespace { auto r=Register<Diagnostic>::withXml(R"XML(<Plugin id="Pandocrator GMPI16 Diagnostic" name="GMPI16 Diagnostic" category="Pandocrator GMPI16"><Audio><Pin name="Input" datatype="float" rate="audio"/><Pin name="Output" datatype="float" rate="audio" direction="out"/><Pin name="Inverted" datatype="float" rate="audio" direction="out"/><Pin name="Gain" datatype="float" default="1"/></Audio></Plugin>)XML"); }
