@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\ERP-2026\Debug\ERP2026.exe"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_synt_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check P001 P001_bad_structure.txt
call :check P002 P002_no_main.txt
call :check P003 P003_bad_func_header.txt
call :check P004 P004_bad_params.txt
call :check P005 P005_bad_block.txt
call :check P006 P006_bad_statement.txt
call :check P007 P007_bad_var_decl.txt
call :check P008 P008_bad_expr.txt
call :check P009 P009_bad_call_args.txt
call :check P010 P010_bad_if_while.txt
call :check P011 P011_missing_semicolon.txt
call :check P012 P012_unexpected_eof.txt
call :check P013 P013_two_main.txt

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo synt: !PASS! / !TOTAL! passed
set "RC=0"
if !FAIL! GTR 0 set "RC=1"
endlocal & set "LAST_PASS=%PASS%" & set "LAST_FAIL=%FAIL%" & exit /b %RC%

:check
if defined FILTER if /i not "%FILTER%"=="%1" exit /b 0
"%EXE%" -in:"%~dp0%2" -out:"%TMPDIR%\%1.asm" -log:"%TMPDIR%\%1.log" -silent >"%TMPDIR%\%1.err" 2>&1
set "EC=!errorlevel!"
if !EC! EQU 0 goto :fail
findstr /C:"[%1]" "%TMPDIR%\%1.log" >nul 2>&1
if errorlevel 1 goto :fail
if defined FILTER (
    echo === [%1] synt/%2 ===
    for %%A in ("%~dp0%2") do set "FSIZE=%%~zA"
    if !FSIZE! LEQ 600 (
        type "%~dp0%2"
    ) else (
        echo [Input size: !FSIZE! bytes]
    )
    echo --- Output ^(exit=!EC!^) ---
    findstr /C:"[%1]" "%TMPDIR%\%1.log"
)
echo [PASS] %1 ^(synt/%2^)
set /a PASS+=1
exit /b 0
:fail
echo [FAIL] %1 ^(synt/%2^) exit=!EC!
if defined FILTER if exist "%TMPDIR%\%1.log" type "%TMPDIR%\%1.log"
set /a FAIL+=1
exit /b 0
