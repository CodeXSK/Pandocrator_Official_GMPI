; Inno Setup script - installs the "Pandocrator GMPI modules" SynthEdit module (.gmpi) into
; SynthEdit's modules folder. Built in CI by .github/workflows/build-module.yml:
;
;     ISCC.exe /DAppVersion=1.0.0 installer\windows\gain.iss
;
; A GMPI module on Windows is a single Gain.gmpi file (a renamed DLL). SynthEdit
; scans its modules folder recursively, so we install into a per-vendor subfolder.

#ifndef AppVersion
  #define AppVersion "0.0.0"
#endif
#define ModuleName "Pandocrator GMPI modules"
#define Vendor "Pandocrator"

[Setup]
AppId={{A84DE889-037A-43CF-93E6-233BC58CA0FC}
AppName={#ModuleName} (SynthEdit module)
AppVersion={#AppVersion}
AppPublisher={#Vendor}
AppPublisherURL=https://synthedit.com/
DefaultDirName={commoncf}\SynthEdit\modules\{#Vendor}
DisableDirPage=yes
DisableProgramGroupPage=yes
UsePreviousAppDir=no
OutputDir=out
OutputBaseFilename=PandocratorGMPI-{#AppVersion}-Windows
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
WizardStyle=modern
PrivilegesRequired=admin
UninstallDisplayName={#ModuleName} module {#AppVersion}

[Files]
Source: "..\..\dist-modules\*.gmpi"; DestDir: "{app}"; Flags: ignoreversion


[Messages]
WelcomeLabel2=This installs the {#ModuleName} module into SynthEdit's modules folder.%n%nPlease close SynthEdit before continuing.
