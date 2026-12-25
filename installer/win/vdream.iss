; SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
; SPDX-License-Identifier: GPL-3.0+

; V.Dream installer. Build it from this folder with:
;   iscc /DAppVersion=2.0.0 vdream.iss
; Next to this file there must be one folder per architecture holding the build
; (the contents of <build>/bin after `cmake --build`):
;   vdream-win-x64\   vdream-win-arm64\   vdream-win-x86\
; Only the folders that exist are packed; the installer picks the one that fits the PC.
; Result: vdream-<version>-windows-installer.exe

#ifndef AppVersion
#  define AppVersion "2.0.0"
#endif

[Setup]
AppId={{5B1F0C7A-93E4-4D52-A6C8-71E0D3B94F26}
AppName=VDream Reborn
AppVersion={#AppVersion}
AppVerName=VDream Reborn {#AppVersion}
AppPublisher=Felzow47
AppPublisherURL=https://github.com/Felzow47
AppSupportURL=https://github.com/Felzow47/vdream-reborn/issues
AppUpdatesURL=https://github.com/Felzow47/vdream-reborn/releases
VersionInfoVersion={#AppVersion}
SetupIconFile=vdream.ico
UninstallDisplayIcon={userappdata}\VDream Reborn\icons\vdream_uninstaller.ico
UninstallDisplayName=VDream Reborn
DefaultDirName={autopf}\VDream Reborn
DefaultGroupName=VDream Reborn
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=.
OutputBaseFilename=vdream-{#AppVersion}-windows-installer
WizardImageFile=vdream.bmp
WizardSmallImageFile=fodsoft.bmp
WizardStyle=modern
Compression=lzma2/max
SolidCompression=yes
UsePreviousAppDir=no
CloseApplications=yes
RestartApplications=no
LicenseFile=..\..\LICENSE
AppCopyright=© 2026 FODSOFT™. Néo Foderé de Frutos. VDream Reborn fork © 2026 Felzow47.

[Messages]
SetupWindowTitle=%1 Installer

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "french"; MessagesFile: "compiler:Languages\French.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[Code]
function IsArm64(): Boolean;
begin
  Result := (ProcessorArchitecture = paArm64);
end;

function IsX64(): Boolean;
begin
  Result := (ProcessorArchitecture = paX64);
end;

function IsX86(): Boolean;
begin
  Result := (ProcessorArchitecture = paX86);
end;

{ The program lives in Program Files; what the person made with it (settings, roms, bios, saves, covers)
  is in %APPDATA%\VDream and survives an uninstall unless they say otherwise. }
procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
var
  dataDir: string;
begin
  if CurUninstallStep = usPostUninstall then
  begin
    dataDir := ExpandConstant('{userappdata}\VDream');
    if DirExists(dataDir) then
      if MsgBox('Do you also want to delete your settings, save games, covers and the games and BIOS files kept in:'#13#10 +
                dataDir + #13#10#13#10 + 'Choose No to keep them.',
                mbConfirmation, MB_YESNO or MB_DEFBUTTON2) = IDYES then
        DelTree(dataDir, True, True, True);
  end;
end;

[Files]
#if DirExists("vdream-win-x86")
Source: "vdream-win-x86\*"; DestDir: "{app}"; Excludes: "portable.txt,*.pdb,*.ilk,*.exp,*.lib"; Flags: recursesubdirs createallsubdirs ignoreversion; Check: IsX86
#endif
#if DirExists("vdream-win-x64")
Source: "vdream-win-x64\*"; DestDir: "{app}"; Excludes: "portable.txt,*.pdb,*.ilk,*.exp,*.lib"; Flags: recursesubdirs createallsubdirs ignoreversion; Check: IsX64
#endif
#if DirExists("vdream-win-arm64")
Source: "vdream-win-arm64\*"; DestDir: "{app}"; Excludes: "portable.txt,*.pdb,*.ilk,*.exp,*.lib"; Flags: recursesubdirs createallsubdirs ignoreversion; Check: IsArm64
#endif
Source: "vdream_uninstaller.ico"; DestDir: "{userappdata}\VDream Reborn\icons"; Flags: ignoreversion

[Icons]
Name: "{autodesktop}\VDream Reborn"; Filename: "{app}\vdream.exe"; Tasks: desktopicon
Name: "{group}\VDream Reborn"; Filename: "{app}\vdream.exe"
Name: "{group}\Update VDream Reborn"; Filename: "{app}\vdupdater.exe"
Name: "{group}\Uninstall VDream Reborn"; Filename: "{uninstallexe}"; IconFilename: "{userappdata}\VDream Reborn\icons\vdream_uninstaller.ico"

[Run]
Filename: "{app}\vdream.exe"; Description: "{cm:LaunchProgram,VDream Reborn}"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
Type: filesandordirs; Name: "{app}\*.old"