@echo off
"%~dp0..\..\ERP-2026\Debug\ERP2026.exe" -in:"%~dp0ok.txt" -out:"%~dp0__no_dir__\out.asm" -log:"%TEMP%\erp_t005.log"
