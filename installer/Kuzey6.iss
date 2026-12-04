; Kuzey 6 - Windows kurulum betigi (Inno Setup 6.3+)
; build.bat veya GitHub Actions tarafindan derlenir.

#define AppName "Kuzey 6"
#define AppVersion "1.0.0"
#define AppPublisher "Kuzey Audio"
#ifndef BuildDir
  #define BuildDir "..\build\Kuzey6_artefacts\Release"
#endif

[Setup]
AppId={{72631C03-98DB-4572-96C6-A62F7406300E}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#AppPublisher}
DefaultDirName={autopf}\{#AppPublisher}\{#AppName}
DefaultGroupName={#AppName}
OutputDir=..\dist
OutputBaseFilename=Kuzey6-Setup-{#AppVersion}
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
DisableProgramGroupPage=yes
UninstallDisplayName={#AppName}

[Languages]
Name: "tr"; MessagesFile: "compiler:Languages\Turkish.isl"
Name: "en"; MessagesFile: "compiler:Default.isl"

[Types]
Name: "full"; Description: "Tam kurulum"
Name: "custom"; Description: "Özel"; Flags: iscustom

[Components]
Name: "vst3"; Description: "VST3 eklentisi (DAW'lar için)"; Types: full custom; Flags: fixed
Name: "standalone"; Description: "Bağımsız uygulama (DAW olmadan çalmak için)"; Types: full

[Files]
Source: "{#BuildDir}\VST3\Kuzey 6.vst3\*"; DestDir: "{commoncf64}\VST3\Kuzey 6.vst3"; Components: vst3; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#BuildDir}\Standalone\Kuzey 6.exe"; DestDir: "{app}"; Components: standalone; Flags: ignoreversion
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion isreadme

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\Kuzey 6.exe"; Components: standalone
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\Kuzey 6.exe"; Components: standalone; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "Masaüstü kısayolu oluştur"; Components: standalone; Flags: unchecked

[Run]
Filename: "{app}\Kuzey 6.exe"; Description: "Kuzey 6'yı şimdi başlat"; Components: standalone; Flags: nowait postinstall skipifsilent

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\Kuzey 6.vst3"
