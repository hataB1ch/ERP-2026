@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set "FILTER=%~1"
set "EXE=%~dp0..\..\..\ERP-2026\Debug\ERP2026.exe"
if not exist "%EXE%" (
    echo [ERROR] Not found: %EXE%
    endlocal & set "LAST_PASS=0" & set "LAST_FAIL=1" & exit /b 1
)
set "TMPDIR=%TEMP%\erp_test_crash_synt_%RANDOM%"
mkdir "%TMPDIR%" 2>nul
set /a PASS=0
set /a FAIL=0

call :check P01_global_var P01_global_var.txt P001 -
call :check P02_stray_statement P02_stray_statement.txt P001 -
call :check P03_extra_close_brace P03_extra_close_brace.txt P001 -
call :check P04_body_semicolon P04_body_semicolon.txt P005 -
call :check P05_body_next_func P05_body_next_func.txt P005 -
call :check P06_func_no_name P06_func_no_name.txt P003 -
call :check P07_func_no_parens P07_func_no_parens.txt P003 -
call :check P08_type_without_name P08_type_without_name.txt P003 -
call :check P09_func_literal_name P09_func_literal_name.txt P003 -
call :check P10_var_no_type P10_var_no_type.txt P007 -
call :check P11_var_no_name P11_var_no_name.txt P007 -
call :check P12_var_ident_no_type P12_var_ident_no_type.txt L010 -
call :check_or P13_params_no_comma P13_params_no_comma.txt L010 P004
call :check_or P14_param_no_type P14_param_no_type.txt L010 P004
call :check P15_param_no_name P15_param_no_name.txt P004 -
call :check P16_param_trailing_comma P16_param_trailing_comma.txt P004 -
call :check P17_param_double_comma P17_param_double_comma.txt P004 -
call :check_or P18_header_no_rparen P18_header_no_rparen.txt P004 P003
call :check P19_no_lbrace P19_no_lbrace.txt P005 -
call :check_or P20_no_rbrace_eof P20_no_rbrace_eof.txt P012 P005
call :check_or P21_nested_no_rbrace P21_nested_no_rbrace.txt P012 P005
call :check P22_expr_unclosed_paren P22_expr_unclosed_paren.txt P008 -
call :check_or P23_expr_extra_rparen P23_expr_extra_rparen.txt P008 P011 P006
call :check P24_square_brackets P24_square_brackets.txt L003 -
call :check P25_expr_missing_operand_right P25_expr_missing_operand_right.txt P008 -
call :check P26_expr_missing_operand_left P26_expr_missing_operand_left.txt P008 -
call :check_or P27_expr_two_operands P27_expr_two_operands.txt P008 P011
call :check P28_expr_double_operator P28_expr_double_operator.txt P008 -
call :check P29_expr_empty P29_expr_empty.txt P008 -
call :check P30_expr_empty_parens P30_expr_empty_parens.txt P008 -
call :check P31_expr_op_op P31_expr_op_op.txt P008 -
call :check_or P32_print_empty P32_print_empty.txt P008 P009
call :check_or P33_call_no_comma P33_call_no_comma.txt P009 P011
call :check P34_call_trailing_comma P34_call_trailing_comma.txt P009 -
call :check P35_call_leading_comma P35_call_leading_comma.txt P009 -
call :check_or P36_call_unclosed P36_call_unclosed.txt P009 P011
call :check P37_if_no_condition P37_if_no_condition.txt P010 -
call :check_or P38_if_no_block P38_if_no_block.txt P010 P005
call :check_or P39_else_alone P39_else_alone.txt P006 P010
call :check_or P40_else_no_block P40_else_no_block.txt P010 P005
call :check_or P41_else_if P41_else_if.txt P010 P005
call :check_or P42_two_else P42_two_else.txt P006 P010
call :check P43_while_no_condition P43_while_no_condition.txt P010 -
call :check_or P44_while_semicolon P44_while_semicolon.txt P010 P005
call :check_or P45_while_no_block P45_while_no_block.txt P010 P005
call :check P46_missing_semicolon_decl P46_missing_semicolon_decl.txt P011 -
call :check P47_missing_semicolon_return P47_missing_semicolon_return.txt P011 -
call :check P48_missing_semicolon_print P48_missing_semicolon_print.txt P011 -
call :check_or P49_inc_literal P49_inc_literal.txt P006 P008
call :check_or P50_inc_no_operand P50_inc_no_operand.txt P006 P008
call :check P51_eof_in_header P51_eof_in_header.txt P012 -
call :check P52_no_main P52_no_main.txt P002 -
call :check P53_two_main P53_two_main.txt P013 -
call :check_ok V01_if_parens_valid V01_if_parens_valid.txt -
call :check_ok V02_while_parens_valid V02_while_parens_valid.txt -

rd /s /q "%TMPDIR%" 2>nul
set /a TOTAL=PASS+FAIL
echo.
echo other/crash_synt: !PASS! / !TOTAL! passed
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
    echo === other/crash_synt/%1 ===
    type "%TMPDIR%\%1.log"
)
echo [PASS] other/crash_synt/%1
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
echo [PASS] other/crash_synt/%1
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
echo [PASS] other/crash_synt/%1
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
echo [PASS] other/crash_synt/%1
set /a PASS+=1
exit /b 0

:fail
echo [FAIL] other/crash_synt/%1
set /a FAIL+=1
exit /b 0
