@echo off
setlocal

set "DumpFolder=C:\TEMP"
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

tasklist /v /fo csv | findstr /i /c:"\"%cmd%\"" > nul  REM Check if already running

if %errorlevel% == 1 (REM Start command in a new process group
    start /b "" cmd /c "%cmd% & set lasterror=%errorlevel%"
    set cmd_pid=%%

    :wait_for_command
    timeout /t 2 /nobreak > nul
    tasklist /v /fo csv /fi "PID eq %cmd_pid%" | findstr /i /c:"\"cmd.exe\"" > nul
    if %errorlevel% == 0 ( goto wait_for_command ) REM Still running, loop

    echo Command finished, PID %cmd_pid% with exit code !lasterror!
    if !lasterror! == 0 (
        echo Command succeeded.
        goto check_for_dumps
    ) else (
        echo Command failed, killing process tree...
        taskkill /f /t /pid %cmd_pid%
    )

) else (
    echo Command appears to be stuck, killing existing process...
    taskkill /f /im cmd.exe /fi "WINDOWTITLE eq \"%cmd%\""
    echo Command failed.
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