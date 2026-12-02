if(COMMAND gmpi_objc_class_suffix)
 gmpi_objc_class_suffix(PandocratorDiagnostic)
endif()
gmpi_plugin(PROJECT_NAME GuiDiagnosticNative16 HAS_GUI FORMATS_LIST GMPI SOURCE_FILES Diagnostic.cpp)
