@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\..\ERP-2026\Debug\ERP2026.exe"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_lexer_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check err_L001 err_L001.txt L001 -lex
call :check err_L002 err_L002.txt L002 -lex
call :check err_L003 err_L003.txt L003 -lex
call :check err_L004 err_L004.txt L004 -lex
call :check err_L005 err_L005.txt L005 -lex
call :check err_L006 err_L006.txt L006 -lex
call :check err_L007 err_L007.txt L007 -lex
call :check err_L008 err_L008.txt L008 -lex
call :check err_L009 err_L009.txt L009 -lex
call :check err_L010 err_L010.txt L010 -lex
call :check err_L011 err_L011.txt L011 -lex
call :check err_L012 err_L012.txt L012 -lex
call :check_all err_multi err_multi.txt L004 L005 L003 L008 L001
call :check_ok ok_ident_max12 ok_ident_max12.txt -lex
call :check_ok ok_keywords_ops ok_keywords_ops.txt -lex
call :check_ok ok_literals ok_literals.txt -lex

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo other/lexer: !PASS! / !TOTAL! passed
set "RC=0"
if !FAIL! GTR 0 set "RC=1"
endlocal & set "LAST_PASS=%PASS%" & set "LAST_FAIL=%FAIL%" & exit /b %RC%

:check
if defined FILTER if /i not "%FILTER%"=="%1" exit /b 0
set "LFLAG="
if "%4"=="-lex" set "LFLAG=-lex"
"%EXE%" -in:"%~dp0%2" -out:"%TMPDIR%\%1.asm" -log:"%TMPDIR%\%1.log" !LFLAG! -silent >nul 2>&1
if errorlevel 1 goto :run_ok
goto :fail
:run_ok
findstr /C:"[%3]" "%TMPDIR%\%1.log" >nul 2>&1
if errorlevel 1 goto :fail
if defined FILTER (
    echo === other/lexer/%1 ===
    type "%TMPDIR%\%1.log"
)
echo [PASS] other/lexer/%1
set /a PASS+=1
exit /b 0

:check_ok
if defined FILTER if /i not "%FILTER%"=="%1" exit /b 0
set "LFLAG="
if "%3"=="-lex" set "LFLAG=-lex"
"%EXE%" -in:"%~dp0%2" -out:"%TMPDIR%\%1.asm" -log:"%TMPDIR%\%1.log" !LFLAG! -silent >nul 2>&1
if errorlevel 1 goto :fail
findstr /R "\[[A-Z][0-9][0-9][0-9]\]" "%TMPDIR%\%1.log" >nul 2>&1
if not errorlevel 1 goto :fail
if defined FILTER type "%TMPDIR%\%1.log"
echo [PASS] other/lexer/%1
set /a PASS+=1
exit /b 0

:check_or
if defined FILTER if /i not "%FILTER%"=="%1" exit /b 0
"%EXE%" -in:"%~dp0%2" -out:"%TMPDIR%\%1.asm" -log:"%TMPDIR%\%1.log" -silent >nul 2>&1
if not errorlevel 1 goto :fail
set "HIT=0"
for %%C in (%3 %4 %5) do (
    findstr /C:"[%%C]" "%TMPDIR%\%1.log" >nul 2>&1 && set "HIT=1"
)
if "!HIT!"=="0" goto :fail
if defined FILTER type "%TMPDIR%\%1.log"
echo [PASS] other/lexer/%1
set /a PASS+=1
exit /b 0

:check_all
if defined FILTER if /i not "%FILTER%"=="%1" exit /b 0
"%EXE%" -in:"%~dp0%2" -out:"%TMPDIR%\%1.asm" -log:"%TMPDIR%\%1.log" -silent >nul 2>&1
if not errorlevel 1 goto :fail
for %%C in (%3 %4 %5 %6 %7) do (
    findstr /C:"[%%C]" "%TMPDIR%\%1.log" >nul 2>&1 || goto :fail
)
if defined FILTER type "%TMPDIR%\%1.log"
echo [PASS] other/lexer/%1
set /a PASS+=1
exit /b 0

:fail
echo [FAIL] other/lexer/%1
set /a FAIL+=1
exit /b 0
