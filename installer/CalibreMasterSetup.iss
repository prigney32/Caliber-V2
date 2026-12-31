; Caliber V2 Windows VST3 & Standalone Installer Script (Inno Setup 6)
; Installs both the x64 VST3 plugin bundle and the Standalone desktop app.

[Setup]
AppId={{8D4F62C1-4A1E-4D7E-9B72-7C91E3A40F12}
AppName=Caliber V2 Mastering Suite
AppVersion=2.0.0
AppPublisher=P. Rigney Audio
DefaultDirName={autopf64}\P. Rigney Audio\Caliber V2
DefaultGroupName=Caliber V2
DirExistsWarning=no
OutputDir=..\dist
OutputBaseFilename=CalibreMaster-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
WizardStyle=modern

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[InstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\Calibre Master.vst3"
Type: filesandordirs; Name: "{commoncf64}\VST3\CalibreMaster"

[Files]
; VST3 Plugin -> C:\Program Files\Common Files\VST3\Caliber V2.vst3
Source: "..\build\CaliberV2_artefacts\Release\VST3\Caliber V2.vst3\*"; DestDir: "{commoncf64}\VST3\Caliber V2.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

; Standalone App -> C:\Program Files\P. Rigney Audio\Caliber V2\Caliber V2.exe
Source: "..\build\CaliberV2_artefacts\Release\Standalone\Caliber V2.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Caliber V2"; Filename: "{app}\Caliber V2.exe"
Name: "{autodesktop}\Caliber V2"; Filename: "{app}\Caliber V2.exe"; Tasks: desktopicon