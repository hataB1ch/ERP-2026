@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\ERP-2026\Debug\ERP2026.exe"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_lex_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check L001 L001_invalid_char.txt
call :check L002 L002_id_too_long.txt
call :check L003 L003_invalid_lexeme.txt
call :check L004 L004_bad_number.txt
call :check L005 L005_num_overflow.txt
call :check L006 L006_unclosed_char.txt
call :check L007 L007_bad_char.txt
call :check L008 L008_unclosed_string.txt
call :check L009 L009_string_too_long.txt
call :check L010 L010_undeclared_id.txt
call :check L011 L011_error_limit.txt
call :check L012 L012_keyword_as_id.txt

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo lex: !PASS! / !TOTAL! passed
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
    echo === [%1] lex/%2 ===
    for %%A in ("%~dp0%2") do set "FSIZE=%%~zA"
    if !FSIZE! LEQ 600 (
        type "%~dp0%2"
    ) else (
        echo [Input size: !FSIZE! bytes]
    )
    echo --- Output ^(exit=!EC!^) ---
    findstr /C:"[%1]" "%TMPDIR%\%1.log"
)
echo [PASS] %1 ^(lex/%2^)
set /a PASS+=1
exit /b 0
:fail
echo [FAIL] %1 ^(lex/%2^) exit=!EC!
if defined FILTER if exist "%TMPDIR%\%1.log" type "%TMPDIR%\%1.log"
set /a FAIL+=1
exit /b 0
