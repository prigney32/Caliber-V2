; Calibre Master Windows VST3 Installer Script (Inno Setup 6)
; Produces CalibreMaster-Setup.exe which installs the VST3 plugin bundle
; (a native x64 Windows DLL packaged as .vst3) into your local VST3 folder.

[Setup]
AppId={{8D4F62C1-4A1E-4D7E-9B72-7C91E3A40F12}
AppName=Calibre Master for Fender Studio Pro
AppVersion=1.0.0
AppPublisher=Calibre Audio
DefaultDirName={commoncf64}\VST3
DisableProgramGroupPage=yes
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

[Messages]
SelectDirDesc=Choose your Windows VST3 plug-in folder (Fender Studio Pro scans C:\Program Files\Common Files\VST3 by default).

[Files]
Source: "..\build\CalibreMaster_artefacts\Release\VST3\Calibre Master.vst3\*"; DestDir: "{app}\Calibre Master.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Run]
Filename: "cmd.exe"; Parameters: "/c echo Calibre Master VST3 installed to {app}\Calibre Master.vst3"; Flags: runhidden
