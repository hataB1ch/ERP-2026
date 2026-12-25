@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\ERP-2026\Debug\ERP2026.exe"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_sem_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check S001 S001_redeclaration.txt
call :check S002 S002_stdlib_conflict.txt
call :check S003 S003_assign_type.txt
call :check S004 S004_arith_type.txt
call :check S005 S005_logic_type.txt
call :check S006 S006_cond_type.txt
call :check S007 S007_arg_count.txt
call :check S008 S008_arg_type.txt
call :check S009 S009_missing_return.txt
call :check S010 S010_bad_return.txt
call :check S011 S011_return_type.txt
call :check S012 S012_div_zero_lit.txt
call :check S013 S013_break_outside.txt
call :check S014 S014_block_scope.txt
call :check S016 S016_main_signature.txt
call :check S017 S017_call_non_func.txt
call :check S018 S018_error_limit.txt

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo sem: !PASS! / !TOTAL! passed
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
    echo === [%1] sem/%2 ===
    for %%A in ("%~dp0%2") do set "FSIZE=%%~zA"
    if !FSIZE! LEQ 600 (
        type "%~dp0%2"
    ) else (
        echo [Input size: !FSIZE! bytes]
    )
    echo --- Output ^(exit=!EC!^) ---
    findstr /C:"[%1]" "%TMPDIR%\%1.log"
)
echo [PASS] %1 ^(sem/%2^)
set /a PASS+=1
exit /b 0
:fail
echo [FAIL] %1 ^(sem/%2^) exit=!EC!
if defined FILTER if exist "%TMPDIR%\%1.log" type "%TMPDIR%\%1.log"
set /a FAIL+=1
exit /b 0
