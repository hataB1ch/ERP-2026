#include "Poliz.h"
#include <cstdio>
#include <string>
#include <vector>

namespace Poliz
{
    struct StackItem
    {
        LT::Entry entry{};
        bool isCallParen = false;
        LT::Entry funcEntry{};
        bool hasArg = false;
        int commas = 0;
    };

    static int getPriority(const LT::Entry& e)
    {
        switch (e.lexema)
        {
        case LEX_INC:
        case LEX_DEC:
            return 7;
        case LEX_MINUS:
            return (e.op == '~') ? 7 : 5;
        case LEX_BINOP:
            return (e.op == '*' || e.op == '/' || e.op == '%') ? 6 : 5;
        case LEX_CMP:
            return 4;
        case LEX_NOT:
            return 3;
        case LEX_AND:
            return 2;
        case LEX_OR:
            return 1;
        default:
            return 0;
        }
    }

    static bool isRightAssociative(const LT::Entry& e)
    {
        return e.lexema == LEX_INC ||
               e.lexema == LEX_DEC ||
               e.lexema == LEX_NOT ||
               (e.lexema == LEX_MINUS && e.op == '~');
    }

    static std::string tokenToStr(const LT::Entry& e, const IT::IdTable& idt)
    {
        char buf[32]{};
        switch (e.lexema)
        {
        case LEX_ID:
            if (e.idxTi >= 0 && e.idxTi < idt.size)
                return idt.table[e.idxTi].id;
            return "?";
        case LEX_LITERAL:
            if (e.idxTi >= 0 && e.idxTi < idt.size)
            {
                const IT::Entry& ie = idt.table[e.idxTi];
                switch (ie.iddatatype)
                {
                case IT::NUM:
                    sprintf_s(buf, sizeof(buf), "%d", static_cast<int>(ie.value.vnum));
                    return buf;
                case IT::SYMB:
                    return std::string("'") + static_cast<char>(ie.value.vsymb) + "'";
                case IT::LOGIC:
                    return ie.value.vlogic ? "true" : "false";
                case IT::TEXT:
                    return std::string("\"") + ie.value.vtext + "\"";
                default:
                    break;
                }
            }
            return "?";
        case LEX_BINOP:
            return std::string(1, e.op);
        case LEX_MINUS:
            return (e.op == '~') ? "neg" : "-";
        case LEX_CMP:
            switch (e.op)
            {
            case '=': return "==";
            case '!': return "!=";
            case '<': return "<";
            case '>': return ">";
            case 'l': return "<=";
            case 'g': return ">=";
            default:  return "==";
            }
        case LEX_INC: return "inc";
        case LEX_DEC: return "dec";
        case LEX_NOT: return "not";
        case LEX_AND: return "and";
        case LEX_OR:  return "or";
        case LEX_LEFTHESIS:  return "(";
        case LEX_RIGHTHESIS: return ")";
        case LEX_COMMA:      return ",";
        case LEX_CALL:
            sprintf_s(buf, sizeof(buf), "@%d", static_cast<int>(static_cast<unsigned char>(e.op)));
            return buf;
        default:
            return std::string(1, e.lexema);
        }
    }

    static std::string formatEntries(const std::vector<LT::Entry>& items, const IT::IdTable& idt)
    {
        std::string res;
        for (size_t i = 0; i < items.size(); ++i)
        {
            if (items[i].lexema == LEX_NOP)
                continue;
            if (!res.empty())
                res += ' ';
            res += tokenToStr(items[i], idt);
        }
        return res;
    }

    static bool convertRange(
        LT::LexTable& lt,
        const IT::IdTable& idt,
        int startPos,
        int endPos,
        std::ostream* logOut,
        std::ostream* consoleOut)
    {
        if (startPos >= endPos)
            return true;

        std::vector<LT::Entry> origTokens;
        origTokens.reserve(static_cast<size_t>(endPos - startPos));
        for (int i = startPos; i < endPos; ++i)
            origTokens.push_back(lt.table[i]);

        std::vector<LT::Entry> out;
        std::vector<StackItem> st;
        bool expectOperand = true;

        for (int i = startPos; i < endPos; ++i)
        {
            LT::Entry e = lt.table[i];
            const char lex = e.lexema;

            switch (lex)
            {
            case LEX_ID:
                if (i + 1 < endPos && lt.table[i + 1].lexema == LEX_LEFTHESIS)
                {
                    if (!st.empty() && st.back().isCallParen)
                        st.back().hasArg = true;

                    StackItem item;
                    item.entry = lt.table[i + 1];
                    item.isCallParen = true;
                    item.funcEntry = e;
                    st.push_back(item);

                    expectOperand = true;
                    ++i;
                    break;
                }
                if (!st.empty() && st.back().isCallParen)
                    st.back().hasArg = true;
                out.push_back(e);
                expectOperand = false;
                break;
            case LEX_LITERAL:
                if (!st.empty() && st.back().isCallParen)
                    st.back().hasArg = true;
                out.push_back(e);
                expectOperand = false;
                break;
            case LEX_LEFTHESIS:
            {
                if (!st.empty() && st.back().isCallParen)
                    st.back().hasArg = true;

                StackItem item;
                item.entry = e;
                item.isCallParen = false;
                st.push_back(item);

                expectOperand = true;
                break;
            }
            case LEX_COMMA:
                while (!st.empty() && st.back().entry.lexema != LEX_LEFTHESIS)
                {
                    out.push_back(st.back().entry);
                    st.pop_back();
                }
                if (!st.empty() && st.back().isCallParen)
                    ++st.back().commas;
                expectOperand = true;
                break;
            case LEX_RIGHTHESIS:
            {
                while (!st.empty() && st.back().entry.lexema != LEX_LEFTHESIS)
                {
                    out.push_back(st.back().entry);
                    st.pop_back();
                }
                if (st.empty())
                    return false;

                const StackItem open = st.back();
                st.pop_back();
                if (open.isCallParen)
                {
                    out.push_back(open.funcEntry);
                    const int arity = open.hasArg ? (open.commas + 1) : 0;
                    out.push_back({ LEX_CALL, open.funcEntry.sn, LT_TI_NULLIDX, static_cast<char>(arity) });
                }
                expectOperand = false;
                break;
            }
            default:
            {
                if (expectOperand && !st.empty() && st.back().isCallParen)
                    st.back().hasArg = true;

                if (lex == LEX_MINUS && expectOperand)
                    e.op = '~';

                const int prio = getPriority(e);
                const bool rightAssoc = isRightAssociative(e);
                while (!st.empty() && st.back().entry.lexema != LEX_LEFTHESIS)
                {
                    const int topPrio = getPriority(st.back().entry);
                    if (!(rightAssoc ? (topPrio > prio) : (topPrio >= prio)))
                        break;
                    out.push_back(st.back().entry);
                    st.pop_back();
                }

                StackItem opItem;
                opItem.entry = e;
                st.push_back(opItem);
                expectOperand = true;
                break;
            }
            }
        }

        while (!st.empty())
        {
            if (st.back().entry.lexema == LEX_LEFTHESIS)
                return false;
            out.push_back(st.back().entry);
            st.pop_back();
        }

        int w = startPos;
        for (size_t k = 0; k < out.size() && w < endPos; ++k)
            lt.table[w++] = out[k];

        const int padSn = lt.table[endPos - 1].sn;
        while (w < endPos)
            lt.table[w++] = { LEX_NOP, padSn, LT_TI_NULLIDX, 0 };

        if (logOut != nullptr || consoleOut != nullptr)
        {
            const std::string line1 = formatEntries(origTokens, idt);
            const std::string line2 = formatEntries(out, idt);
            if (logOut != nullptr)
                *logOut << line1 << "\n" << line2 << std::endl;
            if (consoleOut != nullptr)
                *consoleOut << line1 << "\n" << line2 << std::endl;
        }
        return true;
    }

    static bool convertUntil(
        LT::LexTable& lt,
        const IT::IdTable& idt,
        int& pos,
        char stopLex,
        std::ostream* logOut,
        std::ostream* consoleOut)
    {
        const int start = pos;
        while (pos < lt.size && lt.table[pos].lexema != stopLex && lt.table[pos].lexema != LEX_EOF)
            ++pos;
        if (!convertRange(lt, idt, start, pos, logOut, consoleOut))
            return false;
        if (pos < lt.size && lt.table[pos].lexema == stopLex)
            ++pos;
        return true;
    }

    bool Run(LT::LexTable& lt, const IT::IdTable& idt, std::ostream* logOut, std::ostream* consoleOut)
    {
        if (logOut != nullptr)
            *logOut << "---- Преобразование выражений в ПОЛИЗ ------" << std::endl;
        if (consoleOut != nullptr)
            *consoleOut << "---- Преобразование выражений в ПОЛИЗ ------" << std::endl;

        int pos = 0;
        while (pos < lt.size && lt.table[pos].lexema != LEX_EOF)
        {
            const char lex = lt.table[pos].lexema;

            switch (lex)
            {
            case LEX_FUNC:
                while (pos < lt.size && lt.table[pos].lexema != LEX_LEFTBRACE && lt.table[pos].lexema != LEX_EOF)
                    ++pos;
                if (pos < lt.size && lt.table[pos].lexema == LEX_LEFTBRACE)
                    ++pos;
                break;
            case LEX_VAR:
                pos += 3;
                if (pos < lt.size && lt.table[pos].lexema == LEX_ASSIGN)
                {
                    ++pos;
                    if (!convertUntil(lt, idt, pos, LEX_SEMICOLON, logOut, consoleOut))
                        return false;
                    break;
                }
                if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                    ++pos;
                break;
            case LEX_ID:
            {
                const char nextLex = (pos + 1 < lt.size) ? lt.table[pos + 1].lexema : 0;
                switch (nextLex)
                {
                case LEX_ASSIGN:
                    pos += 2;
                    if (!convertUntil(lt, idt, pos, LEX_SEMICOLON, logOut, consoleOut))
                        return false;
                    break;
                case LEX_LEFTHESIS:
                    if (!convertUntil(lt, idt, pos, LEX_SEMICOLON, logOut, consoleOut))
                        return false;
                    break;
                default:
                    ++pos;
                    break;
                }
                break;
            }
            case LEX_RETURN:
                ++pos;
                if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                {
                    ++pos;
                    break;
                }
                if (!convertUntil(lt, idt, pos, LEX_SEMICOLON, logOut, consoleOut))
                    return false;
                break;
            case LEX_PRINT:
            {
                pos += 2;
                const int start = pos;
                int semi = pos;
                while (semi < lt.size && lt.table[semi].lexema != LEX_SEMICOLON && lt.table[semi].lexema != LEX_EOF)
                    ++semi;
                const int end = (semi > start && lt.table[semi - 1].lexema == LEX_RIGHTHESIS) ? (semi - 1) : semi;
                if (!convertRange(lt, idt, start, end, logOut, consoleOut))
                    return false;
                pos = (semi < lt.size) ? (semi + 1) : semi;
                break;
            }
            case LEX_IF:
            case LEX_WHILE:
                ++pos;
                if (!convertUntil(lt, idt, pos, LEX_LEFTBRACE, logOut, consoleOut))
                    return false;
                break;
            case LEX_INC:
            case LEX_DEC:
            case LEX_READ:
                while (pos < lt.size && lt.table[pos].lexema != LEX_SEMICOLON && lt.table[pos].lexema != LEX_EOF)
                    ++pos;
                if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                    ++pos;
                break;
            default:
                ++pos;
                break;
            }
        }
        return true;
    }
}
