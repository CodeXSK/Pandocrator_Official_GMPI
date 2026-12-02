Official Jeff example integration.
Default Build & Release Module workflow builds Gain only, unchanged. Run manually, do not push tags for this test.
Build Pandocrator using Jeff example builds nine native targets plus Gain, packages only the nine Pandocrator targets.
DSP sources from Pandocrator_GMPI16_All_Modules.zip, GUI sources from supplied native1.6_All(1).zip (v3). No C++ changes. Exact DSP source-to-binary provenance is not established. SDK main is not pinned.
Official installers target Windows modules and native macOS GMPI folders; they do not prove Windows-to-Mac cross-export. Test Gain first using the Windows module and corresponding Mac bundle, then compare.
No actual SDK compilation or SynthEdit runtime validation was performed here.
