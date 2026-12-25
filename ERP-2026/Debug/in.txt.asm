; Сгенерировано транслятором ERP-2026 (MASM x86)
.586
.model flat, stdcall
includelib kernel32.lib
includelib ERP2026Lib.lib

ExitProcess PROTO :DWORD
erp_init PROTO
erp_chk_num PROTO :DWORD
erp_err_div0 PROTO
erp_abs PROTO :DWORD
erp_pow PROTO :DWORD, :DWORD
erp_min PROTO :DWORD, :DWORD
erp_max PROTO :DWORD, :DWORD
erp_code PROTO :DWORD
erp_sign PROTO :DWORD
erp_leng PROTO :DWORD
erp_concat PROTO :DWORD, :DWORD
erp_print_num PROTO :DWORD
erp_print_symb PROTO :DWORD
erp_print_logic PROTO :DWORD
erp_print_text PROTO :DWORD
erp_println_num PROTO :DWORD
erp_println_symb PROTO :DWORD
erp_println_logic PROTO :DWORD
erp_println_text PROTO :DWORD
erp_read_num PROTO
erp_read_symb PROTO

.stack 4096

; Сегмент констант (строковые литералы)
.const
    _empty_str BYTE 0
    str_L10 BYTE 0CFh, 0F0h, 0E8h, 0E2h, 0E5h, 0F2h, 02Ch, 020h, 0
    str_L11 BYTE 045h, 052h, 050h, 0
    str_L22 BYTE 06Ch, 06Fh, 077h, 0
    str_L23 BYTE 06Fh, 074h, 068h, 065h, 072h, 0

; Сегмент данных
.data

; Сегмент кода
.code

; Функция fact
fn_fact PROC
    push ebp
    mov ebp, esp
    ; Строка 5: if
    push DWORD PTR [ebp+8]
    push 1
    pop ecx
    pop eax
    cmp eax, ecx
    setle al
    movzx eax, al
    push eax
    pop eax
    test eax, eax
    jz _L1
    ; Строка 6: return
    push 1
    pop eax
    jmp _ret_fn_fact
_L1:
    ; Строка 8: return
    push DWORD PTR [ebp+8]
    push DWORD PTR [ebp+8]
    push 1
    pop ecx
    pop eax
    sub eax, ecx
    push eax
    call erp_chk_num
    push eax
    call fn_fact
    push eax
    pop ecx
    pop eax
    imul eax, ecx
    push eax
    call erp_chk_num
    push eax
    pop eax
    jmp _ret_fn_fact
_ret_fn_fact:
    mov esp, ebp
    pop ebp
    ret 4
fn_fact ENDP

; Процедура report
fn_report PROC
    push ebp
    mov ebp, esp
    ; Строка 12: if
    push DWORD PTR [ebp+12]
    push 0
    pop ecx
    pop eax
    cmp eax, ecx
    setl al
    movzx eax, al
    push eax
    pop eax
    test eax, eax
    jz _L2
    ; Строка 13: return
    jmp _ret_fn_report
_L2:
    ; Строка 15: print
    push DWORD PTR [ebp+8]
    call erp_print_symb
    ; Строка 16: print
    push 58
    call erp_print_symb
    ; Строка 17: вызов
    push DWORD PTR [ebp+12]
    call erp_println_num
    ; Строка 18: вызов
    push 98
    push 2
    mov eax, DWORD PTR [esp+0]
    xchg eax, DWORD PTR [esp+4]
    mov DWORD PTR [esp+0], eax
    call fn_report
_ret_fn_report:
    mov esp, ebp
    pop ebp
    ret 8
fn_report ENDP

; Процедура main
fn_main PROC
    push ebp
    mov ebp, esp
    sub esp, 28
    ; Строка 22: объявление n
    mov DWORD PTR [ebp-4], 0
    ; Строка 23: объявление ch
    mov DWORD PTR [ebp-8], 0
    ; Строка 24: read n
    call erp_read_num
    mov DWORD PTR [ebp-4], eax
    ; Строка 25: read ch
    call erp_read_symb
    mov DWORD PTR [ebp-8], eax
    ; Строка 27: объявление a
    push 31
    pop DWORD PTR [ebp-12]
    ; Строка 28: объявление b
    push 5
    pop DWORD PTR [ebp-16]
    ; Строка 29: объявление msg
    push offset str_L10
    push offset str_L11
    pop ecx
    pop eax
    push ecx
    push eax
    call erp_concat
    push eax
    pop DWORD PTR [ebp-20]
    ; Строка 30: объявление ok
    push DWORD PTR [ebp-12]
    push DWORD PTR [ebp-16]
    pop ecx
    pop eax
    cmp eax, ecx
    setg al
    movzx eax, al
    push eax
    push DWORD PTR [ebp-12]
    push 0
    pop ecx
    pop eax
    cmp eax, ecx
    setne al
    movzx eax, al
    push eax
    pop ecx
    pop eax
    and eax, ecx
    push eax
    push 0
    pop eax
    xor eax, 1
    push eax
    pop ecx
    pop eax
    or eax, ecx
    push eax
    pop DWORD PTR [ebp-24]
    ; Строка 32: вызов
    push DWORD PTR [ebp-20]
    call erp_println_text
    ; Строка 33: вызов
    push DWORD PTR [ebp-12]
    push DWORD PTR [ebp-16]
    pop ecx
    pop eax
    add eax, ecx
    push eax
    call erp_chk_num
    push eax
    push 2
    pop ecx
    pop eax
    imul eax, ecx
    push eax
    call erp_chk_num
    push eax
    push DWORD PTR [ebp-12]
    push DWORD PTR [ebp-16]
    pop ecx
    pop eax
    test ecx, ecx
    jnz _L3
    call erp_err_div0
_L3:
    cdq
    idiv ecx
    push eax
    call erp_chk_num
    push eax
    pop ecx
    pop eax
    sub eax, ecx
    push eax
    call erp_chk_num
    push eax
    push DWORD PTR [ebp-12]
    push DWORD PTR [ebp-16]
    pop ecx
    pop eax
    test ecx, ecx
    jnz _L4
    call erp_err_div0
_L4:
    cdq
    idiv ecx
    push edx
    pop ecx
    pop eax
    add eax, ecx
    push eax
    call erp_chk_num
    push eax
    call erp_println_num
    ; Строка 34: вызов
    push DWORD PTR [ebp-16]
    pop eax
    neg eax
    push eax
    call erp_chk_num
    push eax
    call erp_println_num
    ; Строка 35: вызов
    push DWORD PTR [ebp-24]
    call erp_println_logic
    ; Строка 37: присваивание b
    mov eax, DWORD PTR [ebp-16]
    inc eax
    push eax
    call erp_chk_num
    mov DWORD PTR [ebp-16], eax
    push eax
    pop DWORD PTR [ebp-16]
    ; Строка 38: dec b
    mov eax, DWORD PTR [ebp-16]
    dec eax
    push eax
    call erp_chk_num
    mov DWORD PTR [ebp-16], eax
    ; Строка 39: вызов
    push 7
    pop eax
    neg eax
    push eax
    call erp_chk_num
    push eax
    call erp_abs
    push eax
    push 2
    push 4
    mov eax, DWORD PTR [esp+0]
    xchg eax, DWORD PTR [esp+4]
    mov DWORD PTR [esp+0], eax
    call erp_pow
    push eax
    pop ecx
    pop eax
    add eax, ecx
    push eax
    call erp_chk_num
    push eax
    push DWORD PTR [ebp-12]
    push DWORD PTR [ebp-16]
    mov eax, DWORD PTR [esp+0]
    xchg eax, DWORD PTR [esp+4]
    mov DWORD PTR [esp+0], eax
    call erp_min
    push eax
    pop ecx
    pop eax
    add eax, ecx
    push eax
    call erp_chk_num
    push eax
    push DWORD PTR [ebp-12]
    push DWORD PTR [ebp-16]
    mov eax, DWORD PTR [esp+0]
    xchg eax, DWORD PTR [esp+4]
    mov DWORD PTR [esp+0], eax
    call erp_max
    push eax
    pop ecx
    pop eax
    add eax, ecx
    push eax
    call erp_chk_num
    push eax
    call erp_println_num
    ; Строка 40: вызов
    push DWORD PTR [ebp-4]
    call fn_fact
    push eax
    call erp_println_num
    ; Строка 41: вызов
    push DWORD PTR [ebp-20]
    call erp_leng
    push eax
    push DWORD PTR [ebp-8]
    call erp_code
    push eax
    pop ecx
    pop eax
    add eax, ecx
    push eax
    call erp_chk_num
    push eax
    call erp_println_num
    ; Строка 42: вызов
    push 65
    call erp_code
    push eax
    push 1
    pop ecx
    pop eax
    add eax, ecx
    push eax
    call erp_chk_num
    push eax
    call erp_sign
    push eax
    call erp_println_symb
    ; Строка 44: if
    push DWORD PTR [ebp-8]
    push 97
    pop ecx
    pop eax
    cmp eax, ecx
    setge al
    movzx eax, al
    push eax
    push DWORD PTR [ebp-8]
    push 122
    pop ecx
    pop eax
    cmp eax, ecx
    setle al
    movzx eax, al
    push eax
    pop ecx
    pop eax
    and eax, ecx
    push eax
    pop eax
    test eax, eax
    jz _L5
    ; Строка 45: вызов
    push offset str_L22
    call erp_println_text
    jmp _L6
_L5:
    ; else
    ; Строка 47: вызов
    push offset str_L23
    call erp_println_text
_L6:
    ; Строка 49: объявление i
    push 0
    pop DWORD PTR [ebp-28]
    ; Строка 50: while
_L7:
    push 5
    push 3
    pop ecx
    pop eax
    cmp eax, ecx
    setg al
    movzx eax, al
    push eax
    pop eax
    test eax, eax
    jz _L8
    ; Строка 51: inc i
    mov eax, DWORD PTR [ebp-28]
    inc eax
    push eax
    call erp_chk_num
    mov DWORD PTR [ebp-28], eax
    ; Строка 52: if
    push DWORD PTR [ebp-28]
    push 3
    pop ecx
    pop eax
    cmp eax, ecx
    setl al
    movzx eax, al
    push eax
    pop eax
    test eax, eax
    jz _L9
    ; Строка 53: continue
    jmp _L7
_L9:
    ; Строка 55: if
    push DWORD PTR [ebp-28]
    push DWORD PTR [ebp-4]
    pop ecx
    pop eax
    cmp eax, ecx
    sete al
    movzx eax, al
    push eax
    pop eax
    test eax, eax
    jz _L10
    ; Строка 56: break
    jmp _L8
_L10:
    jmp _L7
_L8:
    ; Строка 59: вызов
    push 105
    push DWORD PTR [ebp-28]
    mov eax, DWORD PTR [esp+0]
    xchg eax, DWORD PTR [esp+4]
    mov DWORD PTR [esp+0], eax
    call fn_report
_ret_fn_main:
    mov esp, ebp
    pop ebp
    ret
fn_main ENDP

; Точка входа программы
main PROC
    call erp_init
    call fn_main
    push 0
    call ExitProcess
main ENDP
end main
