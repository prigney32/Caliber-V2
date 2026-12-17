; Calibre Master Windows VST3 & Standalone Installer Script (Inno Setup 6)
; Installs both the x64 VST3 plugin bundle and the Standalone desktop app.

[Setup]
AppId={{8D4F62C1-4A1E-4D7E-9B72-7C91E3A40F12}
AppName=Calibre Master for Fender Studio Pro
AppVersion=1.0.0
AppPublisher=Calibre Audio
DefaultDirName={autopf64}\Calibre Master
DefaultGroupName=Calibre Master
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

[Files]
; VST3 Plugin -> C:\Program Files\Common Files\VST3\Calibre Master.vst3
Source: "..\build\CalibreMaster_artefacts\Release\VST3\Calibre Master.vst3\*"; DestDir: "{commoncf64}\VST3\Calibre Master.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

; Standalone App -> C:\Program Files\Calibre Master\Calibre Master.exe
Source: "..\build\CalibreMaster_artefacts\Release\Standalone\Calibre Master.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Calibre Master"; Filename: "{app}\Calibre Master.exe"
Name: "{autodesktop}\Calibre Master"; Filename: "{app}\Calibre Master.exe"; Tasks: desktopicon