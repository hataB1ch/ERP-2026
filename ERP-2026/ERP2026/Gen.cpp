#include "Gen.h"
#include <cstdio>
#include <vector>

namespace Gen
{
    struct Slot
    {
        int itIdx = TI_NULLIDX;
        int offset = 0;
    };

    struct LoopLabels
    {
        int startId = 0;
        int endId = 0;
    };

    struct Generator
    {
        const LT::LexTable& lt;
        const IT::IdTable& idt;
        std::string out;
        std::vector<Slot> slots;
        std::vector<LoopLabels> loops;
        std::string curFunc;
        int labelCounter = 0;

        Generator(const LT::LexTable& plt, const IT::IdTable& pidt) : lt(plt), idt(pidt)
        {
        }

        int nextLabel()
        {
            return ++labelCounter;
        }

        void line(const std::string& s)
        {
            out += s;
            out += "\r\n";
        }

        static std::string intToStr(int v)
        {
            char buf[32]{};
            sprintf_s(buf, sizeof(buf), "%d", v);
            return buf;
        }

        int findSlot(int itIdx) const
        {
            for (size_t i = 0; i < slots.size(); ++i)
            {
                if (slots[i].itIdx == itIdx)
                    return slots[i].offset;
            }
            return 0;
        }

        std::string slotRef(int itIdx) const
        {
            const int off = findSlot(itIdx);
            if (off >= 0)
                return "[ebp+" + intToStr(off) + "]";
            return "[ebp" + intToStr(off) + "]";
        }

        static bool isStdlibName(const std::string& name)
        {
            return name == "abs" || name == "pow" || name == "min" ||
                   name == "max" || name == "code" || name == "sign" || name == "leng";
        }

        static const char* typeSuffix(IT::IDDATATYPE t)
        {
            switch (t)
            {
            case IT::SYMB:  return "symb";
            case IT::LOGIC: return "logic";
            case IT::TEXT:  return "text";
            default:        return "num";
            }
        }

        static const char* cmpInstr(char op)
        {
            switch (op)
            {
            case '=': return "sete";
            case '!': return "setne";
            case '<': return "setl";
            case '>': return "setg";
            case 'l': return "setle";
            case 'g': return "setge";
            default:  return "sete";
            }
        }

        void emitHeader()
        {
            line("; Сгенерировано транслятором ERP-2026 (MASM x86)");
            line(".586");
            line(".model flat, stdcall");
            line("includelib kernel32.lib");
            line("includelib ERP2026Lib.lib");
            line("");
            line("ExitProcess PROTO :DWORD");
            line("erp_init PROTO");
            line("erp_chk_num PROTO :DWORD");
            line("erp_err_div0 PROTO");
            line("erp_abs PROTO :DWORD");
            line("erp_pow PROTO :DWORD, :DWORD");
            line("erp_min PROTO :DWORD, :DWORD");
            line("erp_max PROTO :DWORD, :DWORD");
            line("erp_code PROTO :DWORD");
            line("erp_sign PROTO :DWORD");
            line("erp_leng PROTO :DWORD");
            line("erp_concat PROTO :DWORD, :DWORD");
            line("erp_print_num PROTO :DWORD");
            line("erp_print_symb PROTO :DWORD");
            line("erp_print_logic PROTO :DWORD");
            line("erp_print_text PROTO :DWORD");
            line("erp_println_num PROTO :DWORD");
            line("erp_println_symb PROTO :DWORD");
            line("erp_println_logic PROTO :DWORD");
            line("erp_println_text PROTO :DWORD");
            line("erp_read_num PROTO");
            line("erp_read_symb PROTO");
            line("");
            line(".stack 4096");
            line("");
            line("; Сегмент констант (строковые литералы)");
            line(".const");
            line("    _empty_str BYTE 0");

            for (int i = 0; i < idt.size; ++i)
            {
                const IT::Entry& ie = idt.table[i];
                if (ie.idtype == IT::L && ie.iddatatype == IT::TEXT)
                {
                    std::string def = "    str_" + ie.id + " BYTE ";
                    for (size_t k = 0; k < ie.value.vtext.size(); ++k)
                    {
                        char hbuf[16]{};
                        sprintf_s(hbuf, sizeof(hbuf), "0%02Xh, ", static_cast<unsigned char>(ie.value.vtext[k]));
                        def += hbuf;
                    }
                    def += "0";
                    line(def);
                }
            }

            line("");
            line("; Сегмент данных");
            line(".data");
            line("");
            line("; Сегмент кода");
            line(".code");
        }

        IT::IDDATATYPE emitExpr(int startPos, int endPos)
        {
            std::vector<IT::IDDATATYPE> tstack;

            for (int p = startPos; p < endPos; ++p)
            {
                const LT::Entry& e = lt.table[p];
                if (e.lexema == LEX_NOP)
                    continue;

                switch (e.lexema)
                {
                case LEX_LITERAL:
                {
                    const IT::Entry& ie = idt.table[e.idxTi];
                    switch (ie.iddatatype)
                    {
                    case IT::NUM:
                        line("    push " + intToStr(static_cast<int>(ie.value.vnum)));
                        break;
                    case IT::SYMB:
                        line("    push " + intToStr(static_cast<int>(ie.value.vsymb)));
                        break;
                    case IT::LOGIC:
                        line(std::string("    push ") + (ie.value.vlogic ? "1" : "0"));
                        break;
                    case IT::TEXT:
                        line("    push offset str_" + ie.id);
                        break;
                    default:
                        line("    push 0");
                        break;
                    }
                    tstack.push_back(ie.iddatatype);
                    break;
                }
                case LEX_ID:
                {
                    const char nextLex = (p + 1 < endPos) ? lt.table[p + 1].lexema : 0;
                    if (nextLex == LEX_INC || nextLex == LEX_DEC)
                    {
                        const std::string ref = slotRef(e.idxTi);
                        line("    mov eax, DWORD PTR " + ref);
                        line(nextLex == LEX_INC ? "    inc eax" : "    dec eax");
                        line("    push eax");
                        line("    call erp_chk_num");
                        line("    mov DWORD PTR " + ref + ", eax");
                        line("    push eax");
                        tstack.push_back(IT::NUM);
                        ++p;
                        break;
                    }
                    if (nextLex == LEX_CALL)
                    {
                        const int arity = static_cast<int>(static_cast<unsigned char>(lt.table[p + 1].op));
                        const IT::Entry& fn = idt.table[e.idxTi];
                        const IT::IDDATATYPE lastArg = (!tstack.empty()) ? tstack.back() : IT::UNKNOWN;
                        for (int a = 0; a < arity && !tstack.empty(); ++a)
                            tstack.pop_back();

                        for (int j = 0; j < arity / 2; ++j)
                        {
                            const int offA = j * 4;
                            const int offB = (arity - 1 - j) * 4;
                            line("    mov eax, DWORD PTR [esp+" + intToStr(offA) + "]");
                            line("    xchg eax, DWORD PTR [esp+" + intToStr(offB) + "]");
                            line("    mov DWORD PTR [esp+" + intToStr(offA) + "], eax");
                        }

                        if (fn.id == "println")
                            line(std::string("    call erp_println_") + typeSuffix(lastArg));
                        if (fn.id != "println" && isStdlibName(fn.id))
                            line("    call erp_" + fn.id);
                        if (fn.id != "println" && !isStdlibName(fn.id))
                            line("    call fn_" + fn.id);

                        if (fn.iddatatype != IT::UNKNOWN)
                            line("    push eax");
                        tstack.push_back(fn.iddatatype);
                        ++p;
                        break;
                    }
                    line("    push DWORD PTR " + slotRef(e.idxTi));
                    tstack.push_back(idt.table[e.idxTi].iddatatype);
                    break;
                }
                case LEX_MINUS:
                    if (e.op == '~')
                    {
                        line("    pop eax");
                        line("    neg eax");
                        line("    push eax");
                        line("    call erp_chk_num");
                        line("    push eax");
                    }
                    else
                    {
                        if (tstack.size() >= 2)
                        {
                            tstack.pop_back();
                            tstack.pop_back();
                        }
                        line("    pop ecx");
                        line("    pop eax");
                        line("    sub eax, ecx");
                        line("    push eax");
                        line("    call erp_chk_num");
                        line("    push eax");
                        tstack.push_back(IT::NUM);
                    }
                    break;
                case LEX_BINOP:
                {
                    const IT::IDDATATYPE topType = (!tstack.empty()) ? tstack.back() : IT::NUM;
                    if (tstack.size() >= 2)
                    {
                        tstack.pop_back();
                        tstack.pop_back();
                    }
                    switch (e.op)
                    {
                    case '+':
                        if (topType == IT::TEXT)
                        {
                            line("    pop ecx");
                            line("    pop eax");
                            line("    push ecx");
                            line("    push eax");
                            line("    call erp_concat");
                            line("    push eax");
                            tstack.push_back(IT::TEXT);
                        }
                        else
                        {
                            line("    pop ecx");
                            line("    pop eax");
                            line("    add eax, ecx");
                            line("    push eax");
                            line("    call erp_chk_num");
                            line("    push eax");
                            tstack.push_back(IT::NUM);
                        }
                        break;
                    case '*':
                        line("    pop ecx");
                        line("    pop eax");
                        line("    imul eax, ecx");
                        line("    push eax");
                        line("    call erp_chk_num");
                        line("    push eax");
                        tstack.push_back(IT::NUM);
                        break;
                    case '/':
                    {
                        const int okLbl = nextLabel();
                        line("    pop ecx");
                        line("    pop eax");
                        line("    test ecx, ecx");
                        line("    jnz _L" + intToStr(okLbl));
                        line("    call erp_err_div0");
                        line("_L" + intToStr(okLbl) + ":");
                        line("    cdq");
                        line("    idiv ecx");
                        line("    push eax");
                        line("    call erp_chk_num");
                        line("    push eax");
                        tstack.push_back(IT::NUM);
                        break;
                    }
                    case '%':
                    {
                        const int okLbl = nextLabel();
                        line("    pop ecx");
                        line("    pop eax");
                        line("    test ecx, ecx");
                        line("    jnz _L" + intToStr(okLbl));
                        line("    call erp_err_div0");
                        line("_L" + intToStr(okLbl) + ":");
                        line("    cdq");
                        line("    idiv ecx");
                        line("    push edx");
                        tstack.push_back(IT::NUM);
                        break;
                    }
                    default:
                        tstack.push_back(IT::NUM);
                        break;
                    }
                    break;
                }
                case LEX_CMP:
                    if (tstack.size() >= 2)
                    {
                        tstack.pop_back();
                        tstack.pop_back();
                    }
                    line("    pop ecx");
                    line("    pop eax");
                    line("    cmp eax, ecx");
                    line(std::string("    ") + cmpInstr(e.op) + " al");
                    line("    movzx eax, al");
                    line("    push eax");
                    tstack.push_back(IT::LOGIC);
                    break;
                case LEX_NOT:
                    line("    pop eax");
                    line("    xor eax, 1");
                    line("    push eax");
                    break;
                case LEX_AND:
                    if (tstack.size() >= 2)
                    {
                        tstack.pop_back();
                        tstack.pop_back();
                    }
                    line("    pop ecx");
                    line("    pop eax");
                    line("    and eax, ecx");
                    line("    push eax");
                    tstack.push_back(IT::LOGIC);
                    break;
                case LEX_OR:
                    if (tstack.size() >= 2)
                    {
                        tstack.pop_back();
                        tstack.pop_back();
                    }
                    line("    pop ecx");
                    line("    pop eax");
                    line("    or eax, ecx");
                    line("    push eax");
                    tstack.push_back(IT::LOGIC);
                    break;
                default:
                    break;
                }
            }

            return tstack.empty() ? IT::UNKNOWN : tstack.back();
        }

        int scanUntil(int pos, char stopLex) const
        {
            while (pos < lt.size && lt.table[pos].lexema != stopLex && lt.table[pos].lexema != LEX_EOF)
                ++pos;
            return pos;
        }

        void emitBlock(int& pos)
        {
            if (pos < lt.size && lt.table[pos].lexema == LEX_LEFTBRACE)
                ++pos;

            while (pos < lt.size && lt.table[pos].lexema != LEX_BRACELET && lt.table[pos].lexema != LEX_EOF)
            {
                const char lex = lt.table[pos].lexema;
                const int sn = lt.table[pos].sn;

                switch (lex)
                {
                case LEX_VAR:
                {
                    const IT::IDDATATYPE declType = static_cast<IT::IDDATATYPE>(lt.table[pos + 1].op);
                    const int itIdx = lt.table[pos + 2].idxTi;
                    const std::string ref = slotRef(itIdx);
                    line("    ; Строка " + intToStr(sn) + ": объявление " + idt.table[itIdx].id);
                    pos += 3;
                    if (pos < lt.size && lt.table[pos].lexema == LEX_ASSIGN)
                    {
                        ++pos;
                        const int semi = scanUntil(pos, LEX_SEMICOLON);
                        emitExpr(pos, semi);
                        line("    pop DWORD PTR " + ref);
                        pos = (semi < lt.size) ? (semi + 1) : semi;
                    }
                    else
                    {
                        if (declType == IT::TEXT)
                            line("    mov DWORD PTR " + ref + ", offset _empty_str");
                        else
                            line("    mov DWORD PTR " + ref + ", 0");
                        if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                            ++pos;
                    }
                    break;
                }
                case LEX_ID:
                    if (pos + 1 < lt.size && lt.table[pos + 1].lexema == LEX_ASSIGN)
                    {
                        const int itIdx = lt.table[pos].idxTi;
                        const std::string ref = slotRef(itIdx);
                        line("    ; Строка " + intToStr(sn) + ": присваивание " + idt.table[itIdx].id);
                        pos += 2;
                        const int semi = scanUntil(pos, LEX_SEMICOLON);
                        emitExpr(pos, semi);
                        line("    pop DWORD PTR " + ref);
                        pos = (semi < lt.size) ? (semi + 1) : semi;
                        break;
                    }
                    {
                        line("    ; Строка " + intToStr(sn) + ": вызов");
                        const int semi = scanUntil(pos, LEX_SEMICOLON);
                        const IT::IDDATATYPE rt = emitExpr(pos, semi);
                        if (rt != IT::UNKNOWN)
                            line("    add esp, 4");
                        pos = (semi < lt.size) ? (semi + 1) : semi;
                    }
                    break;
                case LEX_INC:
                case LEX_DEC:
                {
                    const int itIdx = lt.table[pos + 1].idxTi;
                    const std::string ref = slotRef(itIdx);
                    line("    ; Строка " + intToStr(sn) + (lex == LEX_INC ? ": inc " : ": dec ") + idt.table[itIdx].id);
                    line("    mov eax, DWORD PTR " + ref);
                    line(lex == LEX_INC ? "    inc eax" : "    dec eax");
                    line("    push eax");
                    line("    call erp_chk_num");
                    line("    mov DWORD PTR " + ref + ", eax");
                    pos = scanUntil(pos, LEX_SEMICOLON);
                    if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                        ++pos;
                    break;
                }
                case LEX_PRINT:
                {
                    line("    ; Строка " + intToStr(sn) + ": print");
                    pos += 2;
                    const int semi = scanUntil(pos, LEX_SEMICOLON);
                    const int end = (semi > pos && lt.table[semi - 1].lexema == LEX_RIGHTHESIS) ? (semi - 1) : semi;
                    const IT::IDDATATYPE pt = emitExpr(pos, end);
                    line(std::string("    call erp_print_") + typeSuffix(pt));
                    pos = (semi < lt.size) ? (semi + 1) : semi;
                    break;
                }
                case LEX_READ:
                {
                    const int itIdx = lt.table[pos + 2].idxTi;
                    const IT::IDDATATYPE vt = idt.table[itIdx].iddatatype;
                    line("    ; Строка " + intToStr(sn) + ": read " + idt.table[itIdx].id);
                    line(std::string("    call erp_read_") + ((vt == IT::SYMB) ? "symb" : "num"));
                    line("    mov DWORD PTR " + slotRef(itIdx) + ", eax");
                    pos = scanUntil(pos, LEX_SEMICOLON);
                    if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                        ++pos;
                    break;
                }
                case LEX_RETURN:
                    line("    ; Строка " + intToStr(sn) + ": return");
                    ++pos;
                    if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                    {
                        ++pos;
                    }
                    else
                    {
                        const int semi = scanUntil(pos, LEX_SEMICOLON);
                        emitExpr(pos, semi);
                        line("    pop eax");
                        pos = (semi < lt.size) ? (semi + 1) : semi;
                    }
                    line("    jmp _ret_fn_" + curFunc);
                    break;
                case LEX_BREAK:
                    line("    ; Строка " + intToStr(sn) + ": break");
                    if (!loops.empty())
                        line("    jmp _L" + intToStr(loops.back().endId));
                    pos = scanUntil(pos, LEX_SEMICOLON);
                    if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                        ++pos;
                    break;
                case LEX_CONTINUE:
                    line("    ; Строка " + intToStr(sn) + ": continue");
                    if (!loops.empty())
                        line("    jmp _L" + intToStr(loops.back().startId));
                    pos = scanUntil(pos, LEX_SEMICOLON);
                    if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                        ++pos;
                    break;
                case LEX_IF:
                {
                    line("    ; Строка " + intToStr(sn) + ": if");
                    ++pos;
                    const int bracePos = scanUntil(pos, LEX_LEFTBRACE);
                    emitExpr(pos, bracePos);
                    pos = bracePos;

                    const int elseLbl = nextLabel();
                    line("    pop eax");
                    line("    test eax, eax");
                    line("    jz _L" + intToStr(elseLbl));

                    emitBlock(pos);
                    if (pos < lt.size && lt.table[pos].lexema == LEX_ELSE)
                    {
                        const int endLbl = nextLabel();
                        line("    jmp _L" + intToStr(endLbl));
                        line("_L" + intToStr(elseLbl) + ":");
                        line("    ; else");
                        ++pos;
                        emitBlock(pos);
                        line("_L" + intToStr(endLbl) + ":");
                    }
                    else
                    {
                        line("_L" + intToStr(elseLbl) + ":");
                    }
                    break;
                }
                case LEX_WHILE:
                {
                    const int startLbl = nextLabel();
                    const int endLbl = nextLabel();
                    loops.push_back({ startLbl, endLbl });

                    line("    ; Строка " + intToStr(sn) + ": while");
                    line("_L" + intToStr(startLbl) + ":");
                    ++pos;
                    const int bracePos = scanUntil(pos, LEX_LEFTBRACE);
                    emitExpr(pos, bracePos);
                    pos = bracePos;

                    line("    pop eax");
                    line("    test eax, eax");
                    line("    jz _L" + intToStr(endLbl));

                    emitBlock(pos);
                    line("    jmp _L" + intToStr(startLbl));
                    line("_L" + intToStr(endLbl) + ":");
                    loops.pop_back();
                    break;
                }
                case LEX_NOP:
                    ++pos;
                    break;
                default:
                {
                    line("    ; Строка " + intToStr(sn) + ": вызов");
                    const int semi = scanUntil(pos, LEX_SEMICOLON);
                    const IT::IDDATATYPE rt = emitExpr(pos, semi);
                    if (rt != IT::UNKNOWN)
                        line("    add esp, 4");
                    pos = (semi < lt.size) ? (semi + 1) : semi;
                    break;
                }
                }
            }

            if (pos < lt.size && lt.table[pos].lexema == LEX_BRACELET)
                ++pos;
        }

        void collectLocals(int bodyStart, int& localCount)
        {
            int depth = 0;
            int q = bodyStart;
            while (q < lt.size && lt.table[q].lexema != LEX_EOF)
            {
                const char lex = lt.table[q].lexema;
                if (lex == LEX_LEFTBRACE)
                    ++depth;
                if (lex == LEX_BRACELET)
                {
                    --depth;
                    if (depth == 0)
                        break;
                }
                if (lex == LEX_VAR && q + 2 < lt.size)
                {
                    const int itIdx = lt.table[q + 2].idxTi;
                    if (findSlot(itIdx) == 0)
                    {
                        ++localCount;
                        slots.push_back({ itIdx, -4 * localCount });
                    }
                }
                ++q;
            }
        }

        void generate()
        {
            emitHeader();

            int pos = 0;
            while (pos < lt.size && lt.table[pos].lexema != LEX_EOF)
            {
                if (lt.table[pos].lexema != LEX_FUNC)
                {
                    ++pos;
                    continue;
                }

                ++pos;
                const bool isTyped = (pos < lt.size && lt.table[pos].lexema == LEX_TYPE);
                if (isTyped)
                    ++pos;

                const int fIdx = lt.table[pos].idxTi;
                curFunc = idt.table[fIdx].id;
                pos += 2;

                slots.clear();
                loops.clear();
                int paramCount = 0;
                while (pos < lt.size && lt.table[pos].lexema != LEX_RIGHTHESIS)
                {
                    if (lt.table[pos].lexema == LEX_TYPE && pos + 1 < lt.size && lt.table[pos + 1].lexema == LEX_ID)
                    {
                        slots.push_back({ lt.table[pos + 1].idxTi, 8 + 4 * paramCount });
                        ++paramCount;
                        pos += 2;
                        continue;
                    }
                    ++pos;
                }
                if (pos < lt.size && lt.table[pos].lexema == LEX_RIGHTHESIS)
                    ++pos;

                int localCount = 0;
                collectLocals(pos, localCount);

                line("");
                line(std::string(isTyped ? "; Функция " : "; Процедура ") + curFunc);
                line("fn_" + curFunc + " PROC");
                line("    push ebp");
                line("    mov ebp, esp");
                if (localCount > 0)
                    line("    sub esp, " + intToStr(4 * localCount));

                emitBlock(pos);

                line("_ret_fn_" + curFunc + ":");
                line("    mov esp, ebp");
                line("    pop ebp");
                if (paramCount > 0)
                    line("    ret " + intToStr(4 * paramCount));
                else
                    line("    ret");
                line("fn_" + curFunc + " ENDP");
            }

            line("");
            line("; Точка входа программы");
            line("main PROC");
            line("    call erp_init");
            line("    call fn_main");
            line("    push 0");
            line("    call ExitProcess");
            line("main ENDP");
            line("end main");
        }
    };

    bool Run(const LT::LexTable& lextable, const IT::IdTable& idtable, std::string& outAsm)
    {
        Generator gen(lextable, idtable);
        gen.generate();
        outAsm = gen.out;
        return !outAsm.empty();
    }
}
