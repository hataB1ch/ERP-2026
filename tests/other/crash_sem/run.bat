@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\..\ERP-2026\Debug\ERP2026.exe"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_crash_sem_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check S03_main_params S03_main_params.txt S016 -
call :check S03b_main_result S03b_main_result.txt S016 -
call :check S04_redeclaration S04_redeclaration.txt S001 -
call :check S05_stdlib_name_conflict S05_stdlib_name_conflict.txt S002 -
call :check S06_assign_types S06_assign_types.txt S003 -
call :check S07_arith_types S07_arith_types.txt S004 -
call :check S08_logic_types S08_logic_types.txt S005 -
call :check_or S09_strings_in_arith S09_strings_in_arith.txt S004 S005
call :check S10_if_condition_type S10_if_condition_type.txt S006 -
call :check S11_while_condition_type S11_while_condition_type.txt S006 -
call :check S12_arg_count S12_arg_count.txt S007 -
call :check S13_arg_types S13_arg_types.txt S008 -
call :check S14_unknown_function S14_unknown_function.txt L010 -
call :check S15_missing_return S15_missing_return.txt S009 -
call :check S16_procedure_returns_value S16_procedure_returns_value.txt S010 -
call :check S17_return_type S17_return_type.txt S011 -
call :check S18_div_by_zero_literal S18_div_by_zero_literal.txt S012 -
call :check S19_block_scope S19_block_scope.txt S014 -
call :check S20_other_function_scope S20_other_function_scope.txt L010 -
call :check S21_break_outside_loop S21_break_outside_loop.txt S013 -
call :check_or S22_op_not_allowed_for_type S22_op_not_allowed_for_type.txt S004 S005
call :check_or S23_call_before_definition S23_call_before_definition.txt L010 S017
call :check S24_undeclared_variable S24_undeclared_variable.txt L010 -

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo other/crash_sem: !PASS! / !TOTAL! passed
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
    echo === other/crash_sem/%1 ===
    type "%TMPDIR%\%1.log"
)
echo [PASS] other/crash_sem/%1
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
echo [PASS] other/crash_sem/%1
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
echo [PASS] other/crash_sem/%1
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
echo [PASS] other/crash_sem/%1
set /a PASS+=1
exit /b 0

:fail
echo [FAIL] other/crash_sem/%1
set /a FAIL+=1
exit /b 0
