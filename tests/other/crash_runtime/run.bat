@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\..\ERP-2026\Debug\ERP2026.exe"
set "ERPLIB=%~dp0..\..\..\ERP-2026\Debug\ERP2026Lib.lib"
where ml >nul 2>&1
if errorlevel 1 call :init_vs
where ml >nul 2>&1
if errorlevel 1 (
    echo [ERROR] MASM ml.exe not found
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_crash_runtime_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check R01_add_overflow R01_add_overflow.txt R001
call :check R02_mul_overflow R02_mul_overflow.txt R001
call :check R03_inc_overflow R03_inc_overflow.txt R001
call :check R04_dec_overflow R04_dec_overflow.txt R001
call :check R05_neg_min R05_neg_min.txt R001
call :check R06_abs_min R06_abs_min.txt R001
call :check R07_pow_overflow R07_pow_overflow.txt R001
call :check R08_div_zero R08_div_zero.txt R002
call :check R09_mod_zero R09_mod_zero.txt R002
call :check R10_pow_negative R10_pow_negative.txt R003
call :check R11_sign_range R11_sign_range.txt R004
call :check R12_sign_negative R12_sign_negative.txt R004
call :check R13_read_bad_format R13_read_bad_format.txt R005 abc
call :check R14_read_eof R14_read_eof.txt R005

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo other/crash_runtime: !PASS! / !TOTAL! passed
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
if "%~4"=="" goto :run_nostdin
(echo %~4)| "%TMPDIR%\%1.exe" >"%TMPDIR%\%1.out" 2>&1
goto :after_run
:run_nostdin
"%TMPDIR%\%1.exe" <nul >"%TMPDIR%\%1.out" 2>&1
:after_run
set "EC=!errorlevel!"
if !EC! EQU 0 goto :fail
findstr /C:"[%3]" "%TMPDIR%\%1.out" >nul 2>&1
if errorlevel 1 goto :fail
if defined FILTER type "%TMPDIR%\%1.out"
echo [PASS] other/crash_runtime/%1
set /a PASS+=1
exit /b 0
:fail
echo [FAIL] other/crash_runtime/%1
set /a FAIL+=1
exit /b 0
