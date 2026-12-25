@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "TMPDIR=%TEMP%\erp_test_parm_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check T001 T001_no_in.cmd
call :check T002 T002_bad_parm.cmd
call :check T003 T003_no_in_file.cmd
call :check T004 T004_bad_log.cmd
call :check T005 T005_bad_out.cmd

rd /s /q "%TMPDIR%" 2>nul
echo.
set /a TOTAL=PASS+FAIL
echo parm: !PASS! / !TOTAL! passed
set "RC=0"
if !FAIL! GTR 0 set "RC=1"
endlocal & set "LAST_PASS=%PASS%" & set "LAST_FAIL=%FAIL%" & exit /b %RC%

:check
if defined FILTER if /i not "%FILTER%"=="%1" exit /b 0
call "%~dp0%2" >"%TMPDIR%\%1.out" 2>&1
set "EC=!errorlevel!"
if "%1"=="T003" if exist "%TEMP%\erp_t003.log" (
    type "%TEMP%\erp_t003.log" >>"%TMPDIR%\%1.out"
    del /q "%TEMP%\erp_t003.log" 2>nul
)
if "%1"=="T005" if exist "%TEMP%\erp_t005.log" (
    type "%TEMP%\erp_t005.log" >>"%TMPDIR%\%1.out"
    del /q "%TEMP%\erp_t005.log" 2>nul
)
if !EC! EQU 0 goto :fail
findstr /C:"[%1]" "%TMPDIR%\%1.out" >nul 2>&1
if errorlevel 1 goto :fail
if defined FILTER (
    echo === [%1] parm/%2 ===
    type "%~dp0%2"
    echo --- Output ^(exit=!EC!^) ---
    type "%TMPDIR%\%1.out"
)
echo [PASS] %1 ^(parm/%2^)
set /a PASS+=1
exit /b 0
:fail
if defined FILTER type "%TMPDIR%\%1.out"
echo [FAIL] %1 ^(parm/%2^) exit=!EC!
set /a FAIL+=1
exit /b 0
