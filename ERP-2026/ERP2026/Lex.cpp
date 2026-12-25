#include "Lex.h"
#include "FST.h"
#include "Error.h"
#include <cstring>
#include <vector>
#include <string>

namespace Lexer
{
    FST::FST typeFunc("", 5,
        FST::NODE(1, FST::RELATION('f', 1)),
        FST::NODE(1, FST::RELATION('u', 2)),
        FST::NODE(1, FST::RELATION('n', 3)),
        FST::NODE(1, FST::RELATION('c', 4)),
        FST::NODE()
    );

    FST::FST typeReturn("", 7,
        FST::NODE(1, FST::RELATION('r', 1)),
        FST::NODE(1, FST::RELATION('e', 2)),
        FST::NODE(1, FST::RELATION('t', 3)),
        FST::NODE(1, FST::RELATION('u', 4)),
        FST::NODE(1, FST::RELATION('r', 5)),
        FST::NODE(1, FST::RELATION('n', 6)),
        FST::NODE()
    );

    FST::FST typeVar("", 4,
        FST::NODE(1, FST::RELATION('v', 1)),
        FST::NODE(1, FST::RELATION('a', 2)),
        FST::NODE(1, FST::RELATION('r', 3)),
        FST::NODE()
    );

    FST::FST typeNum("", 4,
        FST::NODE(1, FST::RELATION('n', 1)),
        FST::NODE(1, FST::RELATION('u', 2)),
        FST::NODE(1, FST::RELATION('m', 3)),
        FST::NODE()
    );

    FST::FST typeSymb("", 5,
        FST::NODE(1, FST::RELATION('s', 1)),
        FST::NODE(1, FST::RELATION('y', 2)),
        FST::NODE(1, FST::RELATION('m', 3)),
        FST::NODE(1, FST::RELATION('b', 4)),
        FST::NODE()
    );

    FST::FST typeLogic("", 6,
        FST::NODE(1, FST::RELATION('l', 1)),
        FST::NODE(1, FST::RELATION('o', 2)),
        FST::NODE(1, FST::RELATION('g', 3)),
        FST::NODE(1, FST::RELATION('i', 4)),
        FST::NODE(1, FST::RELATION('c', 5)),
        FST::NODE()
    );

    FST::FST typeText("", 5,
        FST::NODE(1, FST::RELATION('t', 1)),
        FST::NODE(1, FST::RELATION('e', 2)),
        FST::NODE(1, FST::RELATION('x', 3)),
        FST::NODE(1, FST::RELATION('t', 4)),
        FST::NODE()
    );

    FST::FST typeIf("", 3,
        FST::NODE(1, FST::RELATION('i', 1)),
        FST::NODE(1, FST::RELATION('f', 2)),
        FST::NODE()
    );

    FST::FST typeElse("", 5,
        FST::NODE(1, FST::RELATION('e', 1)),
        FST::NODE(1, FST::RELATION('l', 2)),
        FST::NODE(1, FST::RELATION('s', 3)),
        FST::NODE(1, FST::RELATION('e', 4)),
        FST::NODE()
    );

    FST::FST typeWhile("", 6,
        FST::NODE(1, FST::RELATION('w', 1)),
        FST::NODE(1, FST::RELATION('h', 2)),
        FST::NODE(1, FST::RELATION('i', 3)),
        FST::NODE(1, FST::RELATION('l', 4)),
        FST::NODE(1, FST::RELATION('e', 5)),
        FST::NODE()
    );

    FST::FST typeBreak("", 6,
        FST::NODE(1, FST::RELATION('b', 1)),
        FST::NODE(1, FST::RELATION('r', 2)),
        FST::NODE(1, FST::RELATION('e', 3)),
        FST::NODE(1, FST::RELATION('a', 4)),
        FST::NODE(1, FST::RELATION('k', 5)),
        FST::NODE()
    );

    FST::FST typeContinue("", 9,
        FST::NODE(1, FST::RELATION('c', 1)),
        FST::NODE(1, FST::RELATION('o', 2)),
        FST::NODE(1, FST::RELATION('n', 3)),
        FST::NODE(1, FST::RELATION('t', 4)),
        FST::NODE(1, FST::RELATION('i', 5)),
        FST::NODE(1, FST::RELATION('n', 6)),
        FST::NODE(1, FST::RELATION('u', 7)),
        FST::NODE(1, FST::RELATION('e', 8)),
        FST::NODE()
    );

    FST::FST typeInc("", 4,
        FST::NODE(1, FST::RELATION('i', 1)),
        FST::NODE(1, FST::RELATION('n', 2)),
        FST::NODE(1, FST::RELATION('c', 3)),
        FST::NODE()
    );

    FST::FST typeDec("", 4,
        FST::NODE(1, FST::RELATION('d', 1)),
        FST::NODE(1, FST::RELATION('e', 2)),
        FST::NODE(1, FST::RELATION('c', 3)),
        FST::NODE()
    );

    FST::FST typePrint("", 6,
        FST::NODE(1, FST::RELATION('p', 1)),
        FST::NODE(1, FST::RELATION('r', 2)),
        FST::NODE(1, FST::RELATION('i', 3)),
        FST::NODE(1, FST::RELATION('n', 4)),
        FST::NODE(1, FST::RELATION('t', 5)),
        FST::NODE()
    );

    FST::FST typeRead("", 5,
        FST::NODE(1, FST::RELATION('r', 1)),
        FST::NODE(1, FST::RELATION('e', 2)),
        FST::NODE(1, FST::RELATION('a', 3)),
        FST::NODE(1, FST::RELATION('d', 4)),
        FST::NODE()
    );

    FST::FST typeTrue("", 5,
        FST::NODE(1, FST::RELATION('t', 1)),
        FST::NODE(1, FST::RELATION('r', 2)),
        FST::NODE(1, FST::RELATION('u', 3)),
        FST::NODE(1, FST::RELATION('e', 4)),
        FST::NODE()
    );

    FST::FST typeFalse("", 6,
        FST::NODE(1, FST::RELATION('f', 1)),
        FST::NODE(1, FST::RELATION('a', 2)),
        FST::NODE(1, FST::RELATION('l', 3)),
        FST::NODE(1, FST::RELATION('s', 4)),
        FST::NODE(1, FST::RELATION('e', 5)),
        FST::NODE()
    );

    FST::FST typeAnd("", 4,
        FST::NODE(1, FST::RELATION('a', 1)),
        FST::NODE(1, FST::RELATION('n', 2)),
        FST::NODE(1, FST::RELATION('d', 3)),
        FST::NODE()
    );

    FST::FST typeOr("", 3,
        FST::NODE(1, FST::RELATION('o', 1)),
        FST::NODE(1, FST::RELATION('r', 2)),
        FST::NODE()
    );

    FST::FST typeNot("", 4,
        FST::NODE(1, FST::RELATION('n', 1)),
        FST::NODE(1, FST::RELATION('o', 2)),
        FST::NODE(1, FST::RELATION('t', 3)),
        FST::NODE()
    );

    FST::FST typeIdentificator("", 2,
        FST::NODE(53,
            FST::RELATION('a', 1), FST::RELATION('b', 1), FST::RELATION('c', 1), FST::RELATION('d', 1),
            FST::RELATION('e', 1), FST::RELATION('f', 1), FST::RELATION('g', 1), FST::RELATION('h', 1),
            FST::RELATION('i', 1), FST::RELATION('j', 1), FST::RELATION('k', 1), FST::RELATION('l', 1),
            FST::RELATION('m', 1), FST::RELATION('n', 1), FST::RELATION('o', 1), FST::RELATION('p', 1),
            FST::RELATION('q', 1), FST::RELATION('r', 1), FST::RELATION('s', 1), FST::RELATION('t', 1),
            FST::RELATION('u', 1), FST::RELATION('v', 1), FST::RELATION('w', 1), FST::RELATION('x', 1),
            FST::RELATION('y', 1), FST::RELATION('z', 1),
            FST::RELATION('A', 1), FST::RELATION('B', 1), FST::RELATION('C', 1), FST::RELATION('D', 1),
            FST::RELATION('E', 1), FST::RELATION('F', 1), FST::RELATION('G', 1), FST::RELATION('H', 1),
            FST::RELATION('I', 1), FST::RELATION('J', 1), FST::RELATION('K', 1), FST::RELATION('L', 1),
            FST::RELATION('M', 1), FST::RELATION('N', 1), FST::RELATION('O', 1), FST::RELATION('P', 1),
            FST::RELATION('Q', 1), FST::RELATION('R', 1), FST::RELATION('S', 1), FST::RELATION('T', 1),
            FST::RELATION('U', 1), FST::RELATION('V', 1), FST::RELATION('W', 1), FST::RELATION('X', 1),
            FST::RELATION('Y', 1), FST::RELATION('Z', 1),
            FST::RELATION('_', 1)
        ),
        FST::NODE(63,
            FST::RELATION('a', 1), FST::RELATION('b', 1), FST::RELATION('c', 1), FST::RELATION('d', 1),
            FST::RELATION('e', 1), FST::RELATION('f', 1), FST::RELATION('g', 1), FST::RELATION('h', 1),
            FST::RELATION('i', 1), FST::RELATION('j', 1), FST::RELATION('k', 1), FST::RELATION('l', 1),
            FST::RELATION('m', 1), FST::RELATION('n', 1), FST::RELATION('o', 1), FST::RELATION('p', 1),
            FST::RELATION('q', 1), FST::RELATION('r', 1), FST::RELATION('s', 1), FST::RELATION('t', 1),
            FST::RELATION('u', 1), FST::RELATION('v', 1), FST::RELATION('w', 1), FST::RELATION('x', 1),
            FST::RELATION('y', 1), FST::RELATION('z', 1),
            FST::RELATION('A', 1), FST::RELATION('B', 1), FST::RELATION('C', 1), FST::RELATION('D', 1),
            FST::RELATION('E', 1), FST::RELATION('F', 1), FST::RELATION('G', 1), FST::RELATION('H', 1),
            FST::RELATION('I', 1), FST::RELATION('J', 1), FST::RELATION('K', 1), FST::RELATION('L', 1),
            FST::RELATION('M', 1), FST::RELATION('N', 1), FST::RELATION('O', 1), FST::RELATION('P', 1),
            FST::RELATION('Q', 1), FST::RELATION('R', 1), FST::RELATION('S', 1), FST::RELATION('T', 1),
            FST::RELATION('U', 1), FST::RELATION('V', 1), FST::RELATION('W', 1), FST::RELATION('X', 1),
            FST::RELATION('Y', 1), FST::RELATION('Z', 1),
            FST::RELATION('_', 1),
            FST::RELATION('0', 1), FST::RELATION('1', 1), FST::RELATION('2', 1), FST::RELATION('3', 1),
            FST::RELATION('4', 1), FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1),
            FST::RELATION('8', 1), FST::RELATION('9', 1)
        )
    );

    FST::FST typeDecLiteral("", 3,
        FST::NODE(19,
            FST::RELATION('0', 2),
            FST::RELATION('1', 1), FST::RELATION('2', 1), FST::RELATION('3', 1), FST::RELATION('4', 1),
            FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1), FST::RELATION('8', 1), FST::RELATION('9', 1),
            FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2), FST::RELATION('4', 2),
            FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2), FST::RELATION('9', 2)
        ),
        FST::NODE(20,
            FST::RELATION('0', 1), FST::RELATION('1', 1), FST::RELATION('2', 1), FST::RELATION('3', 1), FST::RELATION('4', 1),
            FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1), FST::RELATION('8', 1), FST::RELATION('9', 1),
            FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2), FST::RELATION('4', 2),
            FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2), FST::RELATION('9', 2)
        ),
        FST::NODE()
    );

    FST::FST typeHexLiteral("", 4,
        FST::NODE(1, FST::RELATION('0', 1)),
        FST::NODE(1, FST::RELATION('x', 2)),
        FST::NODE(44,
            FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2), FST::RELATION('3', 2),
            FST::RELATION('4', 2), FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2),
            FST::RELATION('8', 2), FST::RELATION('9', 2),
            FST::RELATION('a', 2), FST::RELATION('b', 2), FST::RELATION('c', 2), FST::RELATION('d', 2), FST::RELATION('e', 2), FST::RELATION('f', 2),
            FST::RELATION('A', 2), FST::RELATION('B', 2), FST::RELATION('C', 2), FST::RELATION('D', 2), FST::RELATION('E', 2), FST::RELATION('F', 2),
            FST::RELATION('0', 3), FST::RELATION('1', 3), FST::RELATION('2', 3), FST::RELATION('3', 3),
            FST::RELATION('4', 3), FST::RELATION('5', 3), FST::RELATION('6', 3), FST::RELATION('7', 3),
            FST::RELATION('8', 3), FST::RELATION('9', 3),
            FST::RELATION('a', 3), FST::RELATION('b', 3), FST::RELATION('c', 3), FST::RELATION('d', 3), FST::RELATION('e', 3), FST::RELATION('f', 3),
            FST::RELATION('A', 3), FST::RELATION('B', 3), FST::RELATION('C', 3), FST::RELATION('D', 3), FST::RELATION('E', 3), FST::RELATION('F', 3)
        ),
        FST::NODE()
    );

    struct Token
    {
        std::string text;
        int line = 1;
        int col = 1;
        int errId = 0;
    };

    struct KeywordRule
    {
        FST::FST* fst;
        char lexema;
        char op;
    };

    static KeywordRule keywordRules[] = {
        { &typeFunc,     LEX_FUNC,     0 },
        { &typeReturn,   LEX_RETURN,   0 },
        { &typeVar,      LEX_VAR,      0 },
        { &typeNum,      LEX_TYPE,     static_cast<char>(IT::NUM) },
        { &typeSymb,     LEX_TYPE,     static_cast<char>(IT::SYMB) },
        { &typeLogic,    LEX_TYPE,     static_cast<char>(IT::LOGIC) },
        { &typeText,     LEX_TYPE,     static_cast<char>(IT::TEXT) },
        { &typeIf,       LEX_IF,       0 },
        { &typeElse,     LEX_ELSE,     0 },
        { &typeWhile,    LEX_WHILE,    0 },
        { &typeBreak,    LEX_BREAK,    0 },
        { &typeContinue, LEX_CONTINUE, 0 },
        { &typeInc,      LEX_INC,      0 },
        { &typeDec,      LEX_DEC,      0 },
        { &typePrint,    LEX_PRINT,    0 },
        { &typeRead,     LEX_READ,     0 },
        { &typeTrue,     LEX_LITERAL,  1 },
        { &typeFalse,    LEX_LITERAL,  0 },
        { &typeAnd,      LEX_AND,      0 },
        { &typeOr,       LEX_OR,       0 },
        { &typeNot,      LEX_NOT,      0 }
    };

    bool check(const std::string& s, FST::FST& fst)
    {
        fst.string = s.c_str();
        fst.position = -1;
        memset(fst.rstates, 0xff, sizeof(int) * fst.nstates);
        fst.rstates[0] = 0;
        return FST::execute(fst);
    }

    static int matchKeyword(const std::string& s)
    {
        const size_t count = sizeof(keywordRules) / sizeof(keywordRules[0]);
        for (size_t k = 0; k < count; ++k)
        {
            if (check(s, *keywordRules[k].fst))
                return static_cast<int>(k);
        }
        return -1;
    }

    static IT::IDDATATYPE getDataType(const std::string& s)
    {
        const int kw = matchKeyword(s);
        if (kw >= 0 && keywordRules[kw].lexema == LEX_TYPE)
            return static_cast<IT::IDDATATYPE>(keywordRules[kw].op);
        return IT::UNKNOWN;
    }

    static bool isTypeWord(const std::string& s)
    {
        return getDataType(s) != IT::UNKNOWN;
    }

    static bool classifyDecl(
        const std::vector<Token>& words,
        size_t i,
        bool inFuncParams,
        const std::string& lex,
        IT::IDTYPE& outIdType,
        IT::IDDATATYPE& outDataType)
    {
        if (i >= 2 && words[i - 2].text == "func" && isTypeWord(words[i - 1].text))
        {
            outIdType = IT::F;
            outDataType = getDataType(words[i - 1].text);
            return true;
        }
        if (i >= 1 && words[i - 1].text == "func" && !isTypeWord(lex))
        {
            outIdType = IT::F;
            outDataType = IT::UNKNOWN;
            return true;
        }
        if (i >= 2 && words[i - 2].text == "var" && isTypeWord(words[i - 1].text))
        {
            outIdType = IT::V;
            outDataType = getDataType(words[i - 1].text);
            return true;
        }
        if (inFuncParams && i >= 2 &&
            (words[i - 2].text == "(" || words[i - 2].text == ",") && isTypeWord(words[i - 1].text))
        {
            outIdType = IT::P;
            outDataType = getDataType(words[i - 1].text);
            return true;
        }
        return false;
    }

    static void addStdlibFunc(IT::IdTable& idtable, const std::string& name, IT::IDDATATYPE retType)
    {
        IT::Entry ent;
        ent.id = name;
        ent.scope = "global";
        ent.iddatatype = retType;
        ent.idtype = IT::F;
        ent.idxfirstLE = TI_NULLIDX;
        IT::Add(idtable, ent);
    }

    static void initStdlib(IT::IdTable& idtable)
    {
        addStdlibFunc(idtable, "abs", IT::NUM);
        addStdlibFunc(idtable, "pow", IT::NUM);
        addStdlibFunc(idtable, "min", IT::NUM);
        addStdlibFunc(idtable, "max", IT::NUM);
        addStdlibFunc(idtable, "code", IT::NUM);
        addStdlibFunc(idtable, "sign", IT::SYMB);
        addStdlibFunc(idtable, "leng", IT::NUM);
        addStdlibFunc(idtable, "println", IT::UNKNOWN);
    }

    static void emitLiteral(
        LT::LexTable& lextable,
        IT::IdTable& idtable,
        int& literalCounter,
        const std::string& scope,
        IT::IDDATATYPE dtype,
        int ln,
        IT::Entry& ent)
    {
        ent.id = "L" + std::to_string(literalCounter++);
        ent.scope = scope;
        ent.iddatatype = dtype;
        ent.idtype = IT::L;
        ent.idxfirstLE = lextable.size;
        IT::Add(idtable, ent);
        LT::Add(lextable, { LEX_LITERAL, ln, idtable.size - 1 });
    }

    static bool isWordStart(unsigned char ch) { return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_' || ch >= 192; }
    static bool isDigit(unsigned char ch) { return ch >= '0' && ch <= '9'; }
    static bool isWordCont(unsigned char ch) { return isWordStart(ch) || isDigit(ch); }

    static void addErrToken(std::vector<Token>& words, int id, int ln, int cl)
    {
        Token t;
        t.line = ln;
        t.col = cl;
        t.errId = id;
        words.push_back(t);
    }

    std::vector<Token> Tokenize(const In::IN& in)
    {
        std::vector<Token> words;
        int lineNumber = 1;
        int colNumber = 1;

        for (int i = 0; i < in.size; )
        {
            unsigned char uch = in.text[i];
            char ch = (char)uch;

            if (in.code[uch] == In::IN::F)
            {
                addErrToken(words, 120, lineNumber, colNumber);
                i++;
                colNumber++;
                continue;
            }

            switch (ch)
            {
            case IN_CODE_ENDL:
                lineNumber++;
                colNumber = 1;
                i++;
                continue;
            case ' ':
                colNumber++;
                i++;
                continue;
            case '\'':
            case '\"':
            {
                const bool isChar = (ch == '\'');
                int startLn = lineNumber, startCl = colNumber, startPos = i;
                i++;
                colNumber++;

                bool closed = false;
                while (i < in.size)
                {
                    char c = (char)in.text[i];
                    if (c == IN_CODE_ENDL) break;
                    if (c == ch) { i++; colNumber++; closed = true; break; }
                    if (in.code[in.text[i]] == In::IN::F)
                        addErrToken(words, 120, lineNumber, colNumber);
                    i++;
                    colNumber++;
                }

                if (!closed)
                {
                    addErrToken(words, isChar ? 125 : 127, startLn, startCl);
                }
                else
                {
                    std::string lit((const char*)(in.text + startPos), (size_t)(i - startPos));
                    words.push_back({ lit, startLn, startCl, 0 });
                }
                continue;
            }
            default:
                break;
            }

            if (isWordStart(uch) || isDigit(uch))
            {
                int startLn = lineNumber, startCl = colNumber, startPos = i;
                while (i < in.size && isWordCont(in.text[i]))
                {
                    i++;
                    colNumber++;
                }
                std::string word((const char*)(in.text + startPos), (size_t)(i - startPos));
                words.push_back({ word, startLn, startCl, 0 });
                continue;
            }

            int startLn = lineNumber, startCl = colNumber;
            char next = (i + 1 < in.size) ? (char)in.text[i + 1] : '\0';
            if (next == '=' && (ch == '=' || ch == '!' || ch == '<' || ch == '>'))
            {
                std::string op{ ch, next };
                words.push_back({ op, startLn, startCl, 0 });
                i += 2;
                colNumber += 2;
                continue;
            }

            words.push_back({ std::string(1, ch), startLn, startCl, 0 });
            i++;
            colNumber++;
        }

        return words;
    }

    void Run(LT::LexTable& lextable, IT::IdTable& idtable, const In::IN& in, Error::ERROR_LIST& errors)
    {
        initStdlib(idtable);
        std::vector<Token> words = Tokenize(in);
        int literalCounter = 1;
        std::string currentFunc = "global";
        int braceDepth = 0;
        bool inFuncParams = false;

        for (size_t i = 0; i < words.size(); i++)
        {
            const Token& tok = words[i];
            const std::string& lex = tok.text;
            int ln = tok.line;
            int cl = tok.col;

            if (tok.errId != 0)
            {
                if (!Error::AddError(errors, Error::geterrorin(tok.errId, ln, cl)))
                    break;
                continue;
            }

            if (lex.size() >= 2 && lex.front() == '\'' && lex.back() == '\'')
            {
                std::string val = lex.substr(1, lex.size() - 2);
                if (val.size() != 1)
                {
                    if (!Error::AddError(errors, Error::geterrorin(126, ln, cl, lex.c_str()))) break;
                    continue;
                }
                IT::Entry ent;
                ent.value.vsymb = (unsigned char)val[0];
                emitLiteral(lextable, idtable, literalCounter, currentFunc, IT::SYMB, ln, ent);
                continue;
            }

            if (lex.size() >= 2 && lex.front() == '\"' && lex.back() == '\"')
            {
                std::string val = lex.substr(1, lex.size() - 2);
                if (val.size() > TI_STR_MAXSIZE)
                {
                    if (!Error::AddError(errors, Error::geterrorin(128, ln, cl))) break;
                    continue;
                }
                IT::Entry ent;
                ent.value.vtext = val;
                emitLiteral(lextable, idtable, literalCounter, currentFunc, IT::TEXT, ln, ent);
                continue;
            }

            if (!isWordStart((unsigned char)lex[0]) && !isDigit((unsigned char)lex[0]))
            {
                if (lex.size() == 2 && (lex == "==" || lex == "!=" || lex == "<=" || lex == ">="))
                {
                    char cmpOp = '=';
                    switch (lex[0])
                    {
                    case '!': cmpOp = '!'; break;
                    case '<': cmpOp = 'l'; break;
                    case '>': cmpOp = 'g'; break;
                    default:  cmpOp = '='; break;
                    }
                    LT::Add(lextable, { LEX_CMP, ln, LT_TI_NULLIDX, cmpOp });
                    continue;
                }
                bool stopOnErr = false;
                switch (lex[0])
                {
                case '(':
                    if (i >= 1 && words[i - 1].errId == 0 && isWordStart((unsigned char)words[i - 1].text[0]) && ((i >= 2 && words[i - 2].text == "func") 
                        || (i >= 3 && words[i - 3].text == "func" && isTypeWord(words[i - 2].text))))
                        inFuncParams = true;
                    LT::Add(lextable, { LEX_LEFTHESIS, ln });
                    break;
                case ')':
                    inFuncParams = false;
                    LT::Add(lextable, { LEX_RIGHTHESIS, ln });
                    break;
                case '{':
                    braceDepth++;
                    LT::Add(lextable, { LEX_LEFTBRACE, ln });
                    break;
                case '}':
                    if (braceDepth > 0) braceDepth--;
                    if (braceDepth == 0) currentFunc = "global";
                    LT::Add(lextable, { LEX_BRACELET, ln });
                    break;
                case ';':
                case ',':
                    LT::Add(lextable, { lex[0], ln });
                    break;
                case '=':
                    LT::Add(lextable, { LEX_ASSIGN, ln });
                    break;
                case '+':
                case '*':
                case '/':
                case '%':
                    LT::Add(lextable, { LEX_BINOP, ln, LT_TI_NULLIDX, lex[0] });
                    break;
                case '-':
                    LT::Add(lextable, { LEX_MINUS, ln, LT_TI_NULLIDX, '-' });
                    break;
                case '<':
                case '>':
                    LT::Add(lextable, { LEX_CMP, ln, LT_TI_NULLIDX, lex[0] });
                    break;
                default:
                    if (!Error::AddError(errors, Error::geterrorin(122, ln, cl, lex.c_str()))) stopOnErr = true;
                    break;
                }
                if (stopOnErr) break;
                continue;
            }

            const int kw = matchKeyword(lex);
            if (kw >= 0)
            {
                IT::IDTYPE dummyType = IT::V;
                IT::IDDATATYPE dummyDataType = IT::UNKNOWN;
                if (classifyDecl(words, i, inFuncParams, lex, dummyType, dummyDataType))
                {
                    if (!Error::AddError(errors, Error::geterrorin(131, ln, cl, lex.c_str()))) break;
                    continue;
                }

                const KeywordRule& rule = keywordRules[kw];
                switch (rule.lexema)
                {
                case LEX_LITERAL:
                {
                    IT::Entry ent;
                    ent.value.vlogic = (rule.op != 0);
                    emitLiteral(lextable, idtable, literalCounter, currentFunc, IT::LOGIC, ln, ent);
                    break;
                }
                default:
                    LT::Add(lextable, { rule.lexema, ln, LT_TI_NULLIDX, rule.op });
                    break;
                }
                continue;
            }

            if (check(lex, typeIdentificator))
            {
                if ((int)lex.length() > ID_MAXSIZE)
                {
                    if (!Error::AddError(errors, Error::geterrorin(121, ln, cl, lex.c_str()))) break;
                    continue;
                }

                IT::IDTYPE idtype = IT::V;
                IT::IDDATATYPE iddatatype = IT::UNKNOWN;
                const bool isDeclaringContext = classifyDecl(words, i, inFuncParams, lex, idtype, iddatatype);
                std::string targetScope = currentFunc;
                if (isDeclaringContext && idtype == IT::F)
                {
                    targetScope = "global";
                    currentFunc = lex;
                }

                int idx = IT::IsId(idtable, lex, targetScope);

                if (!isDeclaringContext && idx == TI_NULLIDX)
                {
                    if (!Error::AddError(errors, Error::geterrorin(129, ln, cl, lex.c_str()))) break;
                    continue;
                }

                const bool needAdd = isDeclaringContext && (idx == TI_NULLIDX || idtable.table[idx].scope != targetScope);
                if (needAdd)
                {
                    IT::Entry ent;
                    ent.id = lex;
                    ent.scope = targetScope;
                    ent.iddatatype = iddatatype;
                    ent.idtype = idtype;
                    ent.idxfirstLE = lextable.size;
                    IT::Add(idtable, ent);
                    idx = idtable.size - 1;
                }
                if (!needAdd && idx != TI_NULLIDX && idtable.table[idx].idxfirstLE == TI_NULLIDX)
                    idtable.table[idx].idxfirstLE = lextable.size;

                LT::Add(lextable, { LEX_ID, ln, idx });
                continue;
            }

            if (isDigit((unsigned char)lex[0]))
            {
                int val = 0;
                if (lex.size() >= 2 && lex[0] == '0' && (lex[1] == 'x' || lex[1] == 'X'))
                {
                    if (lex[1] == 'X' || !check(lex, typeHexLiteral) || (lex.size() - 2) > 4)
                    {
                        if (!Error::AddError(errors, Error::geterrorin(123, ln, cl, lex.c_str()))) break;
                        continue;
                    }
                    for (size_t k = 2; k < lex.size(); k++)
                    {
                        char c = lex[k];
                        int d = (c >= '0' && c <= '9') ? (c - '0') : ((c >= 'a' && c <= 'f') ? (10 + c - 'a') : (10 + c - 'A'));
                        val = val * 16 + d;
                    }
                }
                else
                {
                    if (!check(lex, typeDecLiteral))
                    {
                        if (!Error::AddError(errors, Error::geterrorin(123, ln, cl, lex.c_str()))) break;
                        continue;
                    }
                    long long tmp = 0;
                    bool overflow = false;
                    for (char c : lex)
                    {
                        tmp = tmp * 10 + (c - '0');
                        if (tmp > TI_NUM_MAX) { overflow = true; break; }
                    }
                    if (overflow)
                    {
                        if (!Error::AddError(errors, Error::geterrorin(124, ln, cl, lex.c_str()))) break;
                        continue;
                    }
                    val = (int)tmp;
                }

                if (val > TI_NUM_MAX)
                {
                    if (!Error::AddError(errors, Error::geterrorin(124, ln, cl, lex.c_str()))) break;
                    continue;
                }

                IT::Entry ent;
                ent.value.vnum = (short)val;
                emitLiteral(lextable, idtable, literalCounter, currentFunc, IT::NUM, ln, ent);
                continue;
            }

            if (!Error::AddError(errors, Error::geterrorin(122, ln, cl, lex.c_str()))) break;
        }

        int lastSn = (lextable.size > 0) ? lextable.table[lextable.size - 1].sn : 1;
        LT::Add(lextable, { LEX_EOF, lastSn });
    }
}
