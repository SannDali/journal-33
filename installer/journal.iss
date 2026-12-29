#define Version GetFileVersion("..\Journal.exe")
[Setup]
AppId=Journal33.Desktop.Journal
AppName=Журнал 33
AppVersion={#Version}
AppVerName=Журнал 33 {#Version}
VersionInfoVersion={#Version}
VersionInfoDescription=Установка и обновление Журнала 33
DefaultDirName={localappdata}\Programs\Journal33
DisableDirPage=auto
DisableProgramGroupPage=yes
DisableWelcomePage=no
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
MinVersion=10.0
OutputDir=..
OutputBaseFilename=setup
SetupIconFile=..\33.ico
UninstallDisplayIcon={app}\Journal.exe
WizardStyle=modern
Compression=lzma2
SolidCompression=yes
CloseApplications=yes
RestartApplications=no
UsePreviousTasks=yes

[Languages]
Name: "ru"; MessagesFile: "compiler:Languages\Russian.isl"

[Tasks]
Name: "desktopicon"; Description: "Создать ярлык на рабочем столе"

[Files]
Source: "..\Journal.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\WebView2Loader.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "tools\MicrosoftEdgeWebview2Setup.exe"; Flags: dontcopy

[Icons]
Name: "{userprograms}\Журнал 33"; Filename: "{app}\Journal.exe"; WorkingDir: "{app}"; AppUserModelID: "Journal33.Desktop.Journal"
Name: "{userdesktop}\Журнал 33"; Filename: "{app}\Journal.exe"; WorkingDir: "{app}"; AppUserModelID: "Journal33.Desktop.Journal"; Tasks: desktopicon

[Run]
Filename: "{app}\Journal.exe"; Description: "Запустить Журнал 33"; Flags: nowait postinstall skipifsilent

[Code]
function HasRuntime: Boolean;
var
  V: String;
  Key: String;
begin
  Key := 'SOFTWARE\Microsoft\EdgeUpdate\Clients\{F3017226-FE2A-4295-8BDF-00C3A9A7E4C5}';
  Result := (RegQueryStringValue(HKLM32, Key, 'pv', V) and (V <> '') and (V <> '0.0.0.0')) or
            (RegQueryStringValue(HKCU, Key, 'pv', V) and (V <> '') and (V <> '0.0.0.0'));
end;

procedure InitializeWizard;
begin
  if FileExists(AddBackslash(WizardDirValue) + 'Journal.exe') then begin
    WizardForm.WelcomeLabel1.Caption := 'Обновление Журнала 33';
    WizardForm.WelcomeLabel2.Caption := 'Установленная версия будет заменена. Настройки, профиль входа и отметки о выполненных заданиях сохранятся.';
  end else
    WizardForm.WelcomeLabel2.Caption := 'Журнал будет установлен для текущего пользователя Windows. При первом запуске войдите в свой аккаунт Госуслуг.';
  if not HasRuntime then
    WizardForm.WelcomeLabel2.Caption := WizardForm.WelcomeLabel2.Caption + #13#10#13#10 + 'Для загрузки Microsoft Edge WebView2 потребуется интернет.';
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  OldVersion, NewVersion: Int64;
  Code: Integer;
begin
  Result := '';
  if GetPackedVersion(ExpandConstant('{app}\Journal.exe'), OldVersion) and
     StrToVersion('{#Version}', NewVersion) and (OldVersion > NewVersion) then begin
    Result := 'Уже установлена более новая версия Журнала 33.';
    exit;
  end;
  if not HasRuntime then begin
    ExtractTemporaryFile('MicrosoftEdgeWebview2Setup.exe');
    if not Exec(ExpandConstant('{tmp}\MicrosoftEdgeWebview2Setup.exe'), '/silent /install', '', SW_HIDE, ewWaitUntilTerminated, Code) or not HasRuntime then
      Result := 'Не удалось установить Microsoft Edge WebView2. Проверьте подключение к интернету и повторите установку.';
  end;
end;
