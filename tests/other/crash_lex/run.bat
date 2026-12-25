@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\..\ERP-2026\Debug\ERP2026.exe"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_crash_lex_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check L01_invalid_char_1251 L01_invalid_char_1251.txt L001 -
call :check L02_control_char L02_control_char.txt L001 -
call :check L03_ascii_outside_alphabet L03_ascii_outside_alphabet.txt L003 -
call :check L04_unclosed_string L04_unclosed_string.txt L008 -
call :check L05_unclosed_char L05_unclosed_char.txt L006 -
call :check L06_string_too_long L06_string_too_long.txt L009 -
call :check L07_char_too_long L07_char_too_long.txt L007 -
call :check L08_empty_char L08_empty_char.txt L007 -
call :check L09_number_range L09_number_range.txt L005 -
call :check L10_bad_number_base L10_bad_number_base.txt L004 -
call :check L11_unrecognized_lexeme L11_unrecognized_lexeme.txt L003 -
call :check_all L12_token_separation L12_token_separation.txt L004 L010
call :check L13_id_starts_with_digit L13_id_starts_with_digit.txt L004 -
call :check L14_id_forbidden_chars L14_id_forbidden_chars.txt L003 -
call :check L15_id_too_long L15_id_too_long.txt L002 -
call :check L16_keyword_as_id L16_keyword_as_id.txt L012 -
call :check_all L17_error_limit L17_error_limit.txt L003 L011
call :check L18_lextable_overflow L18_lextable_overflow.txt L011 -
call :check L19_idtable_overflow L19_idtable_overflow.txt L011 -

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo other/crash_lex: !PASS! / !TOTAL! passed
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
    echo === other/crash_lex/%1 ===
    type "%TMPDIR%\%1.log"
)
echo [PASS] other/crash_lex/%1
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
echo [PASS] other/crash_lex/%1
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
echo [PASS] other/crash_lex/%1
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
echo [PASS] other/crash_lex/%1
set /a PASS+=1
exit /b 0

:fail
echo [FAIL] other/crash_lex/%1
set /a FAIL+=1
exit /b 0
