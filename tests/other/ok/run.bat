@echo off
chcp 1251 >nul
setlocal DisableDelayedExpansion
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
set "TMPDIR=%TEMP%\erp_test_ok_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check_example
call :check_edge

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo other/ok: %PASS% / %TOTAL% passed
set "RC=0"
if %FAIL% GTR 0 set "RC=1"
endlocal & set "LAST_PASS=%PASS%" & set "LAST_FAIL=%FAIL%" & exit /b %RC%

:init_vs
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" exit /b 1
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -property installationPath`) do set "VSROOT=%%i"
if exist "%VSROOT%\VC\Auxiliary\Build\vcvars32.bat" call "%VSROOT%\VC\Auxiliary\Build\vcvars32.bat" >nul 2>&1
chcp 1251 >nul
exit /b 0

:check_example
if defined FILTER if /i not "%FILTER%"=="example_ERP_2026" exit /b 0
"%EXE%" -in:"%~dp0example_ERP_2026.txt" -out:"%TMPDIR%\ex.asm" -log:"%TMPDIR%\ex.log" -silent >nul 2>&1
if errorlevel 1 goto :fail_ex
ml /nologo /c /coff /Cp /Fo"%TMPDIR%\ex.obj" "%TMPDIR%\ex.asm" >nul 2>&1
if errorlevel 1 goto :fail_ex
link /nologo /SUBSYSTEM:CONSOLE /ENTRY:main /OUT:"%TMPDIR%\ex.exe" "%TMPDIR%\ex.obj" "%ERPLIB%" kernel32.lib >nul 2>&1
if errorlevel 1 goto :fail_ex
(echo 5 q)| "%TMPDIR%\ex.exe" >"%TMPDIR%\ex.out" 2>&1
if errorlevel 1 goto :fail_ex
find /C "Привет, ERP" "%TMPDIR%\ex.out" >nul 2>&1 || goto :fail_ex
for %%L in ("67" "-5" "true" "59" "120" "124" "B" "low" "i:5") do (
    findstr /X /C:%%L "%TMPDIR%\ex.out" >nul 2>&1 || goto :fail_ex
)
if defined FILTER type "%TMPDIR%\ex.out"
echo [PASS] other/ok/example_ERP_2026
set /a PASS+=1
exit /b 0
:fail_ex
echo [FAIL] other/ok/example_ERP_2026
set /a FAIL+=1
exit /b 0

:check_edge
if defined FILTER if /i not "%FILTER%"=="edge_cases" exit /b 0
"%EXE%" -in:"%~dp0edge_cases.txt" -out:"%TMPDIR%\edge.asm" -log:"%TMPDIR%\edge.log" -silent >nul 2>&1
if errorlevel 1 goto :fail_edge
ml /nologo /c /coff /Cp /Fo"%TMPDIR%\edge.obj" "%TMPDIR%\edge.asm" >nul 2>&1
if errorlevel 1 goto :fail_edge
link /nologo /SUBSYSTEM:CONSOLE /ENTRY:main /OUT:"%TMPDIR%\edge.exe" "%TMPDIR%\edge.obj" "%ERPLIB%" kernel32.lib >nul 2>&1
if errorlevel 1 goto :fail_edge
"%TMPDIR%\edge.exe" <nul >"%TMPDIR%\edge.out" 2>&1
if errorlevel 1 goto :fail_edge
for %%L in ("shadow" "42" "13" "-32768" "0" "sib!" "-8" "1") do (
    findstr /X /C:%%L "%TMPDIR%\edge.out" >nul 2>&1 || goto :fail_edge
)
if defined FILTER type "%TMPDIR%\edge.out"
echo [PASS] other/ok/edge_cases
set /a PASS+=1
exit /b 0
:fail_edge
echo [FAIL] other/ok/edge_cases
set /a FAIL+=1
exit /b 0
