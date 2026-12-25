@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
set /a OPASS=0
set /a OFAIL=0

for %%D in (crash_lex crash_synt crash_sem crash_na crash_runtime lexer ok) do (
    set "LAST_PASS=0"
    set "LAST_FAIL=0"
    call "%~dp0%%D\run.bat"
    set /a OPASS+=LAST_PASS
    set /a OFAIL+=LAST_FAIL
)

set /a OTOTAL=OPASS+OFAIL
echo.
echo other total: !OPASS! / !OTOTAL! passed
set "RC=0"
if !OFAIL! GTR 0 set "RC=1"
endlocal & set "LAST_PASS=%OPASS%" & set "LAST_FAIL=%OFAIL%" & exit /b %RC%
