; Inno Setup Script for Crateful
; Compile with Inno Setup 6 (ISCC.exe or Inno Setup Compiler GUI)
; Note: Rebuild a fresh Release binary (cmake --build build --config Release) before compiling this installer.

#define MyAppName "Crateful"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "lightdev09"
#define MyAppURL "https://github.com/lightdev09/Crateful"
#define MyAppExeName "Crateful.exe"
#define MinGWBin "C:\mingw64\bin"

[Setup]
AppId={{8F3B9C1A-4D2E-4A7B-9E12-6C5F2B8A1D09}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={localappdata}\Programs\{#MyAppName}
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=yes
DisableDirPage=no
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
OutputDir=..\Output
OutputBaseFilename=CratefulSetup-{#MyAppVersion}
SetupIconFile=..\assets\icon.ico
UninstallDisplayIcon={app}\{#MyAppExeName}
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Dirs]
; Ensure data/ and data/levels/ exist and are writable for data/completed_levels.txt
Name: "{app}\data"; Permissions: users-modify
Name: "{app}\data\levels"

[Files]
; Main executable
Source: "..\build\bin\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion

; MinGW runtime DLLs required by Crateful.exe
Source: "{#MinGWBin}\libgcc_s_seh-1.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#MinGWBin}\libstdc++-6.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#MinGWBin}\libwinpthread-1.dll"; DestDir: "{app}"; Flags: ignoreversion

; Game runtime assets (top-level only; excludes assets\Showcase\ marketing media)
Source: "..\assets\*"; DestDir: "{app}\assets"; Flags: ignoreversion

; All 50 game levels placed under data\levels\
Source: "..\Levels\*.txt"; DestDir: "{app}\data\levels"; Flags: ignoreversion

; Credits file
Source: "..\Credit.md"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; WorkingDir: "{app}"; Flags: nowait postinstall skipifsilent
