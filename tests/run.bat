@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "ARG=%~1"

if "%ARG%"=="" goto :run_core
if /i "%ARG%"=="all" goto :run_all
if /i "%ARG%"=="other" (
    call "%~dp0other\run.bat"
    exit /b !errorlevel!
)
for %%G in (parm lex synt sem runtime) do (
    if /i "%ARG%"=="%%G" (
        call "%~dp0%%G\run.bat"
        exit /b !errorlevel!
    )
)
for %%G in (crash_lex crash_synt crash_sem crash_na crash_runtime lexer ok) do (
    if /i "%ARG%"=="%%G" (
        call "%~dp0other\%%G\run.bat"
        exit /b !errorlevel!
    )
)

set "P=%ARG:~0,1%"
if /i "%P%"=="T" call "%~dp0parm\run.bat" "%ARG%" & exit /b !errorlevel!
if /i "%P%"=="L" call "%~dp0lex\run.bat" "%ARG%" & exit /b !errorlevel!
if /i "%P%"=="P" call "%~dp0synt\run.bat" "%ARG%" & exit /b !errorlevel!
if /i "%P%"=="S" call "%~dp0sem\run.bat" "%ARG%" & exit /b !errorlevel!
if /i "%P%"=="R" call "%~dp0runtime\run.bat" "%ARG%" & exit /b !errorlevel!
if /i "%ARG%"=="example_ERP_2026" call "%~dp0other\ok\run.bat" "%ARG%" & exit /b !errorlevel!
if /i "%ARG%"=="edge_cases" call "%~dp0other\ok\run.bat" "%ARG%" & exit /b !errorlevel!

echo Usage: run.bat [all ^| other ^| parm ^| lex ^| synt ^| sem ^| runtime ^| CODE]
exit /b 1

:run_core
set /a TPASS=0
set /a TFAIL=0
for %%G in (parm lex synt sem runtime) do (
    set "LAST_PASS=0"
    set "LAST_FAIL=0"
    call "%~dp0%%G\run.bat"
    set /a TPASS+=LAST_PASS
    set /a TFAIL+=LAST_FAIL
)
set /a TTOTAL=TPASS+TFAIL
echo.
echo ========================================
echo Result: !TPASS! / !TTOTAL! passed
echo ========================================
if !TFAIL! GTR 0 exit /b 1
exit /b 0

:run_all
set /a TPASS=0
set /a TFAIL=0
for %%G in (parm lex synt sem runtime) do (
    set "LAST_PASS=0"
    set "LAST_FAIL=0"
    call "%~dp0%%G\run.bat"
    set /a TPASS+=LAST_PASS
    set /a TFAIL+=LAST_FAIL
)
set "LAST_PASS=0"
set "LAST_FAIL=0"
call "%~dp0other\run.bat"
set /a TPASS+=LAST_PASS
set /a TFAIL+=LAST_FAIL
set /a TTOTAL=TPASS+TFAIL
echo.
echo ========================================
echo Result ^(ALL^): !TPASS! / !TTOTAL! passed
echo ========================================
if !TFAIL! GTR 0 exit /b 1
exit /b 0
