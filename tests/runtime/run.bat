@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\ERP-2026\Debug\ERP2026.exe"
set "ERPLIB=%~dp0..\..\ERP-2026\Debug\ERP2026Lib.lib"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
if not exist "%ERPLIB%" (
    echo [ERROR] Not found: %ERPLIB%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)

where ml >nul 2>&1
if errorlevel 1 call :init_vs
where ml >nul 2>&1
if errorlevel 1 (
    echo [ERROR] MASM ml.exe not found
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)

set "TMPDIR=%TEMP%\erp_test_runtime_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check R001 R001_num_overflow.txt
call :check R002 R002_div_zero.txt
call :check R003 R003_pow_neg.txt
call :check R004 R004_sign_range.txt
call :check R005 R005_bad_input.txt abc

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo runtime: !PASS! / !TOTAL! passed
set "RC=0"
if !FAIL! GTR 0 set "RC=1"
endlocal & set "LAST_PASS=%PASS%" & set "LAST_FAIL=%FAIL%" & exit /b %RC%

:init_vs
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" exit /b 1
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -property installationPath`) do set "VSROOT=%%i"
if exist "%VSROOT%\VC\Auxiliary\Build\vcvars32.bat" call "%VSROOT%\VC\Auxiliary\Build\vcvars32.bat" >nul 2>&1
chcp 1251 >nul
exit /b 0

:check
if defined FILTER if /i not "%FILTER%"=="%1" exit /b 0
"%EXE%" -in:"%~dp0%2" -out:"%TMPDIR%\%1.asm" -log:"%TMPDIR%\%1.log" -silent >nul 2>&1
if errorlevel 1 goto :fail
ml /nologo /c /coff /Cp /Fo"%TMPDIR%\%1.obj" "%TMPDIR%\%1.asm" >nul 2>&1
if errorlevel 1 goto :fail
link /nologo /SUBSYSTEM:CONSOLE /ENTRY:main /OUT:"%TMPDIR%\%1.exe" "%TMPDIR%\%1.obj" "%ERPLIB%" kernel32.lib >nul 2>&1
if errorlevel 1 goto :fail
if "%~3"=="" goto :run_nostdin
(echo %~3)| "%TMPDIR%\%1.exe" >"%TMPDIR%\%1.out" 2>&1
goto :after_run
:run_nostdin
"%TMPDIR%\%1.exe" <nul >"%TMPDIR%\%1.out" 2>&1
:after_run
set "EC=!errorlevel!"
if !EC! EQU 0 goto :fail
findstr /C:"[%1]" "%TMPDIR%\%1.out" >nul 2>&1
if errorlevel 1 goto :fail
if defined FILTER (
    echo === [%1] runtime/%2 ===
    type "%~dp0%2"
    if not "%~3"=="" echo --- Stdin: %~3 ---
    echo --- Output ^(exit=!EC!^) ---
    type "%TMPDIR%\%1.out"
)
echo [PASS] %1 ^(runtime/%2^)
set /a PASS+=1
exit /b 0
:fail
echo [FAIL] %1 ^(runtime/%2^)
if defined FILTER if exist "%TMPDIR%\%1.out" type "%TMPDIR%\%1.out"
set /a FAIL+=1
exit /b 0
