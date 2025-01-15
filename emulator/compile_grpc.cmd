@echo off
setlocal

set "DumpFolder=%~1"
shift /1
set cmd=%*

set retries=3

REM Enable WER
reg add "HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting" /v Disabled /t REG_DWORD /d 0 /f
reg add "HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting" /v DontShowUI /t REG_DWORD /d 0 /f
reg add "HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps" /v DumpFolder /t REG_EXPAND_SZ /d "%DumpFolder%" /f
reg add "HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps" /v DumpCount /t REG_DWORD /d 10 /f
reg add "HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps" /v DumpType /t REG_DWORD /d 2 /f

:retry
echo %cmd%
%cmd%
if %errorlevel% == 0 (
    echo Command succeeded.
    goto check_for_dumps
)

set /a retries-=1
if %retries% == 0 (
    echo Command failed after multiple retries.
    goto check_for_dumps
)

echo Command failed, retrying (%retries% retries remaining)...
timeout /t 2 /nobreak > nul
goto retry

:check_for_dumps
echo Checking for crash dumps in %DumpFolder%...
dir /b "%DumpFolder%\*.dmp" 2>nul | findstr /i "protoc" >nul
if %errorlevel% == 0 (
    echo Crash dump found!
    REM Report the crash dump
) else (
    echo No crash dump found.
)

:disable_wer
REM Disable WER (optional)
reg add "HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting" /v Disabled /t REG_DWORD /d 1 /f

endlocal
exit /b %errorlevel%