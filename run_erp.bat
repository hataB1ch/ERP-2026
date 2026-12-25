@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion

set "ROOT=%~dp0"
set "EXE="
set "ERPLIB="

for %%D in (
    "%ROOT%ERP-2026\Debug"
    "%ROOT%Debug"
    "%ROOT:~0,-1%"
) do (
    if not defined EXE if exist "%%~D\ERP2026.exe" if exist "%%~D\ERP2026Lib.lib" (
        set "EXE=%%~D\ERP2026.exe"
        set "ERPLIB=%%~D\ERP2026Lib.lib"
    )
)

if not defined EXE (
    echo [ERROR] Не найдены ERP2026.exe и ERP2026Lib.lib.
    pause
    exit /b 1
)

where ml >nul 2>&1
if errorlevel 1 call :init_vs
where ml >nul 2>&1
if errorlevel 1 (
    echo [ERROR] Не найден ассемблер MASM ^(ml.exe^). Установите Visual Studio Build Tools с C++.
    pause
    exit /b 1
)

set "INTERACTIVE=0"
set "SRC=%~1"
set "EXTRA=%~2 %~3 %~4"

if "%SRC%"=="" (
    set "INTERACTIVE=1"
    goto :ask_file
)
goto :run_pipeline

:ask_file
echo.
echo Компилятор : %EXE%
echo Библиотека : %ERPLIB%
echo.
set "SRC="
set /p "SRC=Введите путь к .txt файлу (Enter = example ERP-2026.txt): "
if not defined SRC set "SRC=%ROOT%example ERP-2026.txt"
set "SRC=%SRC:"=%"

:run_pipeline
if not exist "%SRC%" (
    echo [ERROR] Файл не найден: "%SRC%"
    if "%INTERACTIVE%"=="1" goto :after_run
    exit /b 1
)

set "WORKDIR=%ROOT%_run"
if not exist "%WORKDIR%" mkdir "%WORKDIR%"
set "ASM=%WORKDIR%\out.asm"
set "LOG=%WORKDIR%\out.log"
set "OBJ=%WORKDIR%\out.obj"
set "OUTEXE=%WORKDIR%\out.exe"

echo.
echo [1/4] Трансляция: "%SRC%"
"%EXE%" -in:"%SRC%" -out:"%ASM%" -log:"%LOG%" %EXTRA%
if errorlevel 1 (
    set "RC=!ERRORLEVEL!"
    echo [ERROR] Ошибка трансляции ^(код !RC!^). Лог: "%LOG%"
    if "%INTERACTIVE%"=="1" goto :after_run
    exit /b !RC!
)

echo [2/4] Ассемблирование: ml /c /coff /Cp
ml /nologo /c /coff /Cp /Fo"%OBJ%" "%ASM%"
if errorlevel 1 (
    set "RC=!ERRORLEVEL!"
    echo [ERROR] Ошибка ml.exe ^(код !RC!^).
    if "%INTERACTIVE%"=="1" goto :after_run
    exit /b !RC!
)

echo [3/4] Компоновка: link /SUBSYSTEM:CONSOLE
link /nologo /SUBSYSTEM:CONSOLE /OUT:"%OUTEXE%" "%OBJ%" "%ERPLIB%" kernel32.lib
if errorlevel 1 (
    set "RC=!ERRORLEVEL!"
    echo [ERROR] Ошибка link.exe ^(код !RC!^).
    if "%INTERACTIVE%"=="1" goto :after_run
    exit /b !RC!
)

echo [4/4] Запуск "%OUTEXE%":
echo ----------------------------------------
"%OUTEXE%"
set "RC=!ERRORLEVEL!"
echo ----------------------------------------
echo Программа завершилась с кодом !RC!.

if "%INTERACTIVE%"=="1" goto :after_run
exit /b !RC!

:after_run
echo.
set "NEXT="
set /p "NEXT=Enter - выход, r - запустить другой файл: "
if /i "%NEXT%"=="r" goto :ask_file
exit /b %RC%

:init_vs
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" exit /b 1
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -property installationPath`) do set "VSROOT=%%i"
if exist "%VSROOT%\VC\Auxiliary\Build\vcvars32.bat" call "%VSROOT%\VC\Auxiliary\Build\vcvars32.bat" >nul 2>&1
chcp 1251 >nul
exit /b 0
