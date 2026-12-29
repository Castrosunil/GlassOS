#define AppName "Glass OS"
#define AppVersion "0.1.0"
#define AppPublisher "Glass OS contributors"
#define AppExeName "GlassOS.exe"

[Setup]
AppId={{A6C83F1A-5B61-4C7E-9F07-GLASSOS001}}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#AppPublisher}
DefaultDirName={autopf}\Glass OS
DefaultGroupName=Glass OS
OutputDir=..\installer-output
OutputBaseFilename=GlassOS-Setup
Compression=lzma
SolidCompression=yes
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=lowest
UninstallDisplayName=Glass OS
WizardStyle=modern

[Files]
Source: "..\build\Release\GlassOS.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\Release\shaders\*"; DestDir: "{app}\shaders"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\build\Release\config\*"; DestDir: "{app}\config"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\LICENSE"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\NOTICE.md"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Glass OS"; Filename: "{app}\{#AppExeName}"
Name: "{autodesktop}\Glass OS"; Filename: "{app}\{#AppExeName}"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; Flags: unchecked

[Run]
Filename: "{app}\{#AppExeName}"; Description: "Launch Glass OS"; Flags: nowait postinstall skipifsilent
