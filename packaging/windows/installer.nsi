; AICL IDE Windows installer (NSIS 3.x, Unicode)
; Version 0.2.13 — Windows 10 x64 first; Windows 7 / 32-bit NOT VERIFIED yet.
; Expects prebuilt binaries in <repo>\dist\ (AICL-IDE.exe, aicl.exe).
; Build via build_installer.sh (makensis installer.nsi).

Unicode True
!include "MUI2.nsh"
!include "StrFunc.nsh"
!include "WinMessages.nsh"
${StrStr}
${StrRep}
${UnStrRep}

!define APP_NAME "AICL"
!define APP_VERSION "0.2.13"
!define PUBLISHER "zhonglike"
!define REPO "..\.."
!define DIST "${REPO}\dist"

Name "${APP_NAME} ${APP_VERSION}"
OutFile "${DIST}\AICL-Setup-${APP_VERSION}.exe"
InstallDir "$LOCALAPPDATA\Programs\AICL"
InstallDirRegKey HKCU "Software\AICL" "InstallDir"
RequestExecutionLevel user
SetCompressor /SOLID lzma
BrandingText "AICL — AI-Native Universal Computing Language"

VIProductVersion "0.2.13.0"
VIAddVersionKey "ProductName" "AICL IDE"
VIAddVersionKey "FileVersion" "${APP_VERSION}"
VIAddVersionKey "CompanyName" "${PUBLISHER}"
VIAddVersionKey "FileDescription" "AICL IDE installer (.aijs == .aicl)"

!define MUI_ICON "${REPO}\assets\aicl.ico"
!define MUI_UNICON "${REPO}\assets\aicl.ico"
!define MUI_ABORTWARNING
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\AICL-IDE.exe"
!define MUI_FINISHPAGE_RUN_TEXT "Launch AICL IDE"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "SimpChinese"

; ------------------------------------------------------------------ main
Section "AICL IDE + Compiler + Runtime (required)" SecMain
    SectionIn RO
    ; close a running old IDE so its exe is not locked during upgrade
    nsExec::Exec 'taskkill /IM AICL-IDE.exe /F'
    Sleep 500
    SetOutPath "$INSTDIR"
    File "${DIST}\AICL-IDE.exe"
    File "${DIST}\aicl.exe"
    File "${REPO}\assets\aicl.ico"

    ; Examples and docs are included when present in the repo checkout.
    !if /FileExists "${REPO}\examples\*.*"
        SetOutPath "$INSTDIR\examples"
        File /r "${REPO}\examples\*.*"
    !endif
    !if /FileExists "${REPO}\docs\*.*"
        SetOutPath "$INSTDIR\docs"
        File /r "${REPO}\docs\*.*"
    !endif
    SetOutPath "$INSTDIR"
    !if /FileExists "${REPO}\README.md"
        File "${REPO}\README.md"
    !endif
    !if /FileExists "${REPO}\SPEC.md"
        File "${REPO}\SPEC.md"
    !endif
    !if /FileExists "${REPO}\LICENSE"
        File "${REPO}\LICENSE"
    !endif

    WriteUninstaller "$INSTDIR\Uninstall.exe"
    WriteRegStr HKCU "Software\AICL" "InstallDir" "$INSTDIR"
    WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL" \
        "DisplayName" "AICL IDE ${APP_VERSION}"
    WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL" \
        "UninstallString" '"$INSTDIR\Uninstall.exe"'
    WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL" \
        "DisplayVersion" "${APP_VERSION}"
    WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL" \
        "Publisher" "${PUBLISHER}"
    WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL" \
        "DisplayIcon" "$INSTDIR\aicl.ico"
    WriteRegDWORD HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL" \
        "NoModify" 1
    WriteRegDWORD HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL" \
        "NoRepair" 1

    ; Start menu shortcuts
    CreateDirectory "$SMPROGRAMS\AICL"
    CreateShortcut "$SMPROGRAMS\AICL\AICL IDE.lnk" "$INSTDIR\AICL-IDE.exe"
    CreateShortcut "$SMPROGRAMS\AICL\Uninstall AICL.lnk" "$INSTDIR\Uninstall.exe"
SectionEnd

; ------------------------------------------------- file association
; .aijs and .aicl are the SAME source format: one ProgID, one handler.
Section "File association (.aijs / .aicl)" SecAssoc
    WriteRegStr HKCU "Software\Classes\.aijs" "" "AICL.Source"
    WriteRegStr HKCU "Software\Classes\.aicl" "" "AICL.Source"
    WriteRegStr HKCU "Software\Classes\AICL.Source" "" "AICL Source (.aijs / .aicl)"
    WriteRegStr HKCU "Software\Classes\AICL.Source\DefaultIcon" "" "$INSTDIR\aicl.ico,0"
    WriteRegStr HKCU "Software\Classes\AICL.Source\shell\open\command" "" \
        '"$INSTDIR\AICL-IDE.exe" "%1"'
    WriteRegStr HKCU "Software\Classes\AICL.Source\shell\run" "" "Run with AICL"
    WriteRegStr HKCU "Software\Classes\AICL.Source\shell\run\command" "" \
        '"$INSTDIR\aicl.exe" run "%1"'
    ; Notify Explorer that associations changed.
    System::Call 'shell32::SHChangeNotify(i 0x08000000, i 0, i 0, i 0)'
SectionEnd

; ------------------------------------------------------------------ PATH
Section /o "Add AICL to user PATH (aicl command)" SecPath
    ReadRegStr $0 HKCU "Environment" "Path"
    ${StrStr} $1 $0 "$INSTDIR"
    StrCmp $1 "" 0 path_done
        StrCmp $0 "" path_set_empty
        WriteRegExpandStr HKCU "Environment" "Path" "$0;$INSTDIR"
        Goto path_broadcast
    path_set_empty:
        WriteRegExpandStr HKCU "Environment" "Path" "$INSTDIR"
    path_broadcast:
        SendMessage ${HWND_BROADCAST} ${WM_SETTINGCHANGE} 0 \
            "STR:Environment" /TIMEOUT=5000
    path_done:
SectionEnd

Section /o "Desktop shortcut" SecDesktop
    CreateShortcut "$DESKTOP\AICL IDE.lnk" "$INSTDIR\AICL-IDE.exe"
SectionEnd

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
    !insertmacro MUI_DESCRIPTION_TEXT ${SecMain} \
        "AICL IDE, compiler and runtime (aicl.exe), examples and docs."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecAssoc} \
        "Open .aijs and .aicl files with AICL IDE (identical format, one handler)."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecPath} \
        "Add the install folder to the user PATH so 'aicl' works in any terminal."
    !insertmacro MUI_DESCRIPTION_TEXT ${SecDesktop} \
        "Create an AICL IDE shortcut on the desktop."
!insertmacro MUI_FUNCTION_DESCRIPTION_END

; ------------------------------------------------------------------ uninstall
Section "Uninstall"
    Delete "$SMPROGRAMS\AICL\AICL IDE.lnk"
    Delete "$SMPROGRAMS\AICL\Uninstall AICL.lnk"
    RMDir "$SMPROGRAMS\AICL"
    Delete "$DESKTOP\AICL IDE.lnk"

    ; Remove file association only if it still points to us.
    ReadRegStr $0 HKCU "Software\Classes\.aijs" ""
    StrCmp $0 "AICL.Source" 0 +2
        DeleteRegKey HKCU "Software\Classes\.aijs"
    ReadRegStr $0 HKCU "Software\Classes\.aicl" ""
    StrCmp $0 "AICL.Source" 0 +2
        DeleteRegKey HKCU "Software\Classes\.aicl"
    DeleteRegKey HKCU "Software\Classes\AICL.Source"
    System::Call 'shell32::SHChangeNotify(i 0x08000000, i 0, i 0, i 0)'

    ; Remove install dir from user PATH (both ";dir" and "dir;" forms).
    ReadRegStr $0 HKCU "Environment" "Path"
    ${UnStrRep} $0 $0 ";$INSTDIR" ""
    ${UnStrRep} $0 $0 "$INSTDIR;" ""
    ${UnStrRep} $0 $0 "$INSTDIR" ""
    WriteRegExpandStr HKCU "Environment" "Path" "$0"
    SendMessage ${HWND_BROADCAST} ${WM_SETTINGCHANGE} 0 \
        "STR:Environment" /TIMEOUT=5000

    Delete "$INSTDIR\AICL-IDE.exe"
    Delete "$INSTDIR\aicl.exe"
    Delete "$INSTDIR\README.md"
    Delete "$INSTDIR\SPEC.md"
    Delete "$INSTDIR\LICENSE"
    RMDir /r "$INSTDIR\examples"
    RMDir /r "$INSTDIR\docs"
    Delete "$INSTDIR\Uninstall.exe"
    RMDir "$INSTDIR"

    DeleteRegKey HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\AICL"
    DeleteRegKey HKCU "Software\AICL"
SectionEnd
