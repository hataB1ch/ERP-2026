#include "Sem.h"
#include <string>
#include <vector>

namespace Sem
{
    struct FuncInfo
    {
        std::string name;
        IT::IDDATATYPE retType = IT::UNKNOWN;
        std::vector<IT::IDDATATYPE> params;
        bool isStdlib = false;
        bool anyArgType = false;
        int itIdx = TI_NULLIDX;
    };

    struct LocalVar
    {
        std::string name;
        IT::IDDATATYPE type = IT::UNKNOWN;
        int itIdx = TI_NULLIDX;
    };

    struct Analyzer
    {
        LT::LexTable& lt;
        IT::IdTable& idt;
        Error::ERROR_LIST& errors;

        std::vector<FuncInfo> funcs;
        std::vector<std::vector<LocalVar>> blocks;
        std::vector<int> claimedItIndices;

        std::string curFuncName;
        IT::IDDATATYPE curFuncRet = IT::UNKNOWN;
        int whileDepth = 0;

        Analyzer(LT::LexTable& plt, IT::IdTable& pidt, Error::ERROR_LIST& perrors)
            : lt(plt), idt(pidt), errors(perrors)
        {
            initStdlib();
        }

        void addErr(int id, int line, const char* detail = nullptr)
        {
            if (detail != nullptr && detail[0] != '\0')
                Error::AddError(errors, Error::geterrorin(id, line, -1, detail));
            else
                Error::AddError(errors, Error::geterrorin(id, line, -1));
        }

        void skipIf(int& pos, char lex)
        {
            if (pos < lt.size && lt.table[pos].lexema == lex)
                ++pos;
        }

        IT::IDDATATYPE checkArithBin(IT::IDDATATYPE left, IT::IDDATATYPE right, bool allowText, int opSn)
        {
            if (left == IT::UNKNOWN || right == IT::UNKNOWN)
                return IT::UNKNOWN;
            if (left == IT::NUM && right == IT::NUM)
                return IT::NUM;
            if (allowText && left == IT::TEXT && right == IT::TEXT)
                return IT::TEXT;
            addErr(703, opSn);
            return IT::UNKNOWN;
        }

        void initStdlib()
        {
            funcs.push_back({ "abs", IT::NUM, { IT::NUM }, true, false, 0 });
            funcs.push_back({ "pow", IT::NUM, { IT::NUM, IT::NUM }, true, false, 1 });
            funcs.push_back({ "min", IT::NUM, { IT::NUM, IT::NUM }, true, false, 2 });
            funcs.push_back({ "max", IT::NUM, { IT::NUM, IT::NUM }, true, false, 3 });
            funcs.push_back({ "code", IT::NUM, { IT::SYMB }, true, false, 4 });
            funcs.push_back({ "sign", IT::SYMB, { IT::NUM }, true, false, 5 });
            funcs.push_back({ "leng", IT::NUM, { IT::TEXT }, true, false, 6 });
            funcs.push_back({ "println", IT::UNKNOWN, { IT::UNKNOWN }, true, true, 7 });
        }

        int findFunc(const std::string& name) const
        {
            for (size_t i = 0; i < funcs.size(); ++i)
            {
                if (funcs[i].name == name)
                    return static_cast<int>(i);
            }
            return -1;
        }

        const LocalVar* findLocal(const std::string& name) const
        {
            for (int b = static_cast<int>(blocks.size()) - 1; b >= 0; --b)
            {
                for (size_t v = 0; v < blocks[b].size(); ++v)
                {
                    if (blocks[b][v].name == name)
                        return &blocks[b][v];
                }
            }
            return nullptr;
        }

        bool isItIndexClaimed(int idx) const
        {
            for (size_t i = 0; i < claimedItIndices.size(); ++i)
            {
                if (claimedItIndices[i] == idx)
                    return true;
            }
            return false;
        }

        bool isZeroLiteralOperand(int startPos, int endPos) const
        {
            while (startPos < endPos &&
                   lt.table[startPos].lexema == LEX_LEFTHESIS &&
                   lt.table[endPos - 1].lexema == LEX_RIGHTHESIS)
            {
                ++startPos;
                --endPos;
            }
            while (startPos < endPos && lt.table[startPos].lexema == LEX_MINUS)
                ++startPos;

            if (endPos - startPos == 1 && lt.table[startPos].lexema == LEX_LITERAL)
            {
                const int idx = lt.table[startPos].idxTi;
                if (idx >= 0 && idx < idt.size &&
                    idt.table[idx].iddatatype == IT::NUM &&
                    idt.table[idx].value.vnum == 0)
                {
                    return true;
                }
            }
            return false;
        }

        IT::IDDATATYPE resolveVarAt(int pos)
        {
            const int idxTi = lt.table[pos].idxTi;
            const std::string name = (idxTi >= 0 && idxTi < idt.size) ? idt.table[idxTi].id : "";
            const LocalVar* lv = findLocal(name);
            if (lv == nullptr)
            {
                addErr(713, lt.table[pos].sn, name.c_str());
                return IT::UNKNOWN;
            }
            lt.table[pos].idxTi = lv->itIdx;
            return lv->type;
        }

        IT::IDDATATYPE checkCall(int& pos, bool inExpr)
        {
            const int namePos = pos;
            const int callSn = lt.table[namePos].sn;
            const int origIdx = lt.table[namePos].idxTi;
            const std::string fname = (origIdx >= 0 && origIdx < idt.size) ? idt.table[origIdx].id : "";

            pos += 2;
            std::vector<IT::IDDATATYPE> argTypes;
            if (pos < lt.size && lt.table[pos].lexema == LEX_RIGHTHESIS)
            {
                ++pos;
            }
            else
            {
                while (pos < lt.size)
                {
                    argTypes.push_back(parseExpr(pos));
                    if (pos < lt.size && lt.table[pos].lexema == LEX_COMMA)
                    {
                        ++pos;
                        continue;
                    }
                    skipIf(pos, LEX_RIGHTHESIS);
                    break;
                }
            }

            if (findLocal(fname) != nullptr)
            {
                addErr(716, callSn, fname.c_str());
                return IT::UNKNOWN;
            }

            const int fi = findFunc(fname);
            if (fi < 0)
            {
                addErr(716, callSn, fname.c_str());
                return IT::UNKNOWN;
            }

            const FuncInfo& fn = funcs[fi];
            if (fn.itIdx >= 0)
                lt.table[namePos].idxTi = fn.itIdx; // перепривязываем вызов в LT напрямую на запись 
                                                    // функции в IT для Poliz и Gen
            if (argTypes.size() != fn.params.size())
            {
                addErr(706, callSn, fname.c_str());
            }
            if (argTypes.size() == fn.params.size() && !fn.anyArgType)
            {
                for (size_t m = 0; m < argTypes.size(); ++m)
                {
                    if (argTypes[m] != IT::UNKNOWN && argTypes[m] != fn.params[m])
                        addErr(707, callSn, fname.c_str());
                }
            }

            if (inExpr && fn.retType == IT::UNKNOWN)
            {
                addErr(703, callSn, fname.c_str());
                return IT::UNKNOWN;
            }
            return fn.retType;
        }

        IT::IDDATATYPE parseUnary(int& pos)
        {
            const char lex = lt.table[pos].lexema;
            const int sn = lt.table[pos].sn;

            switch (lex)
            {
            case LEX_MINUS:
            {
                ++pos;
                const IT::IDDATATYPE t = parseUnary(pos);
                if (t != IT::UNKNOWN && t != IT::NUM)
                {
                    addErr(703, sn);
                    return IT::UNKNOWN;
                }
                return t;
            }
            case LEX_INC:
            case LEX_DEC:
            {
                ++pos;
                const IT::IDDATATYPE t = resolveVarAt(pos);
                ++pos;
                if (t != IT::UNKNOWN && t != IT::NUM)
                {
                    addErr(703, sn);
                    return IT::UNKNOWN;
                }
                return t;
            }
            case LEX_LEFTHESIS:
            {
                ++pos;
                const IT::IDDATATYPE t = parseExpr(pos);
                skipIf(pos, LEX_RIGHTHESIS);
                return t;
            }
            case LEX_LITERAL:
            {
                const int idx = lt.table[pos].idxTi;
                ++pos;
                return (idx >= 0 && idx < idt.size) ? idt.table[idx].iddatatype : IT::UNKNOWN;
            }
            case LEX_ID:
            {
                if (pos + 1 < lt.size && lt.table[pos + 1].lexema == LEX_LEFTHESIS)
                    return checkCall(pos, true);
                const IT::IDDATATYPE t = resolveVarAt(pos);
                ++pos;
                return t;
            }
            default:
                ++pos;
                return IT::UNKNOWN;
            }
        }

        IT::IDDATATYPE parseMul(int& pos)
        {
            IT::IDDATATYPE left = parseUnary(pos);
            while (pos < lt.size && lt.table[pos].lexema == LEX_BINOP &&
                   (lt.table[pos].op == '*' || lt.table[pos].op == '/' || lt.table[pos].op == '%'))
            {
                const char op = lt.table[pos].op;
                const int opSn = lt.table[pos].sn;
                ++pos;

                const int rStart = pos;
                const IT::IDDATATYPE right = parseUnary(pos);
                const int rEnd = pos;

                if ((op == '/' || op == '%') && isZeroLiteralOperand(rStart, rEnd))
                    addErr(711, opSn);

                left = checkArithBin(left, right, false, opSn);
            }
            return left;
        }

        IT::IDDATATYPE parseAdd(int& pos)
        {
            IT::IDDATATYPE left = parseMul(pos);
            while (pos < lt.size &&
                   ((lt.table[pos].lexema == LEX_BINOP && lt.table[pos].op == '+') ||
                    lt.table[pos].lexema == LEX_MINUS))
            {
                const bool isPlus = (lt.table[pos].lexema == LEX_BINOP && lt.table[pos].op == '+');
                const int opSn = lt.table[pos].sn;
                ++pos;
                const IT::IDDATATYPE right = parseMul(pos);

                left = checkArithBin(left, right, isPlus, opSn);
            }
            return left;
        }

        IT::IDDATATYPE parseCmp(int& pos)
        {
            IT::IDDATATYPE left = parseAdd(pos);
            if (pos < lt.size && lt.table[pos].lexema == LEX_CMP)
            {
                const char op = lt.table[pos].op;
                const int opSn = lt.table[pos].sn;
                ++pos;
                const IT::IDDATATYPE right = parseAdd(pos);

                if (left == IT::UNKNOWN || right == IT::UNKNOWN)
                {
                    left = IT::UNKNOWN;
                }
                else
                {
                    const bool isEqOp = (op == '=' || op == '!');
                    const bool typesOk = (left == right) &&
                        (left == IT::NUM || left == IT::SYMB || (isEqOp && left == IT::LOGIC));
                    if (!typesOk)
                    {
                        addErr(704, opSn);
                        left = IT::UNKNOWN;
                    }
                    else
                    {
                        left = IT::LOGIC;
                    }
                }

                while (pos < lt.size && lt.table[pos].lexema == LEX_CMP)
                {
                    const int chainSn = lt.table[pos].sn;
                    ++pos;
                    parseAdd(pos);
                    addErr(704, chainSn);
                    left = IT::UNKNOWN;
                }
            }
            return left;
        }

        IT::IDDATATYPE parseNot(int& pos)
        {
            if (pos < lt.size && lt.table[pos].lexema == LEX_NOT)
            {
                const int opSn = lt.table[pos].sn;
                ++pos;
                const IT::IDDATATYPE t = parseNot(pos);
                if (t == IT::UNKNOWN)
                    return IT::UNKNOWN;
                if (t != IT::LOGIC)
                {
                    addErr(704, opSn);
                    return IT::UNKNOWN;
                }
                return IT::LOGIC;
            }
            return parseCmp(pos);
        }

        IT::IDDATATYPE parseLogicChain(int& pos, char opLex)
        {
            IT::IDDATATYPE left = (opLex == LEX_OR) ? parseLogicChain(pos, LEX_AND) : parseNot(pos);
            while (pos < lt.size && lt.table[pos].lexema == opLex)
            {
                const int opSn = lt.table[pos].sn;
                ++pos;
                const IT::IDDATATYPE right = (opLex == LEX_OR) ? parseLogicChain(pos, LEX_AND) : parseNot(pos);
                if (left == IT::UNKNOWN || right == IT::UNKNOWN)
                {
                    left = IT::UNKNOWN;
                    continue;
                }
                if (left == IT::LOGIC && right == IT::LOGIC)
                {
                    left = IT::LOGIC;
                    continue;
                }
                addErr(704, opSn);
                left = IT::UNKNOWN;
            }
            return left;
        }

        IT::IDDATATYPE parseExpr(int& pos)
        {
            return parseLogicChain(pos, LEX_OR);
        }
        bool parseBlock(int& pos, bool pushNewScope)
        {
            skipIf(pos, LEX_LEFTBRACE);

            if (pushNewScope)
                blocks.push_back({});

            bool guaranteedReturn = false;

            while (pos < lt.size && lt.table[pos].lexema != LEX_BRACELET && lt.table[pos].lexema != LEX_EOF)
            {
                const char lex = lt.table[pos].lexema;
                const int sn = lt.table[pos].sn;

                switch (lex)
                {
                case LEX_VAR:
                {
                    const IT::IDDATATYPE declType = static_cast<IT::IDDATATYPE>(lt.table[pos + 1].op);
                    const int namePos = pos + 2;
                    const int origIdx = lt.table[namePos].idxTi;
                    const std::string vname = (origIdx >= 0 && origIdx < idt.size) ? idt.table[origIdx].id : "";
                    const int declSn = lt.table[namePos].sn;

                    const bool isDup = (findLocal(vname) != nullptr);
                    if (isDup)
                        addErr(700, declSn, vname.c_str());

                    pos += 3;
                    if (pos < lt.size && lt.table[pos].lexema == LEX_ASSIGN)
                    {
                        const int eqSn = lt.table[pos].sn;
                        ++pos;
                        const IT::IDDATATYPE rhs = parseExpr(pos);
                        if (rhs != IT::UNKNOWN && rhs != declType)
                            addErr(702, eqSn, vname.c_str());
                    }
                    skipIf(pos, LEX_SEMICOLON);

                    if (!isDup)
                    {
                        int useIdx = origIdx;
                        if (useIdx < 0 || isItIndexClaimed(useIdx))
                        {
                            IT::Entry ent;
                            ent.id = vname;
                            ent.scope = curFuncName;
                            ent.iddatatype = declType;
                            ent.idtype = IT::V;
                            ent.idxfirstLE = namePos;
                            IT::Add(idt, ent);
                            useIdx = idt.size - 1;
                            lt.table[namePos].idxTi = useIdx;
                        }
                        else
                        {
                            idt.table[useIdx].iddatatype = declType;
                            idt.table[useIdx].idtype = IT::V;
                        }
                        claimedItIndices.push_back(useIdx);
                        blocks.back().push_back({ vname, declType, useIdx });
                    }
                    break;
                }
                case LEX_ID:
                {
                    const char nextLex = (pos + 1 < lt.size) ? lt.table[pos + 1].lexema : 0;
                    switch (nextLex)
                    {
                    case LEX_ASSIGN:
                    {
                        const IT::IDDATATYPE lhs = resolveVarAt(pos);
                        const int eqSn = lt.table[pos + 1].sn;
                        pos += 2;
                        const IT::IDDATATYPE rhs = parseExpr(pos);
                        if (lhs != IT::UNKNOWN && rhs != IT::UNKNOWN && lhs != rhs)
                            addErr(702, eqSn);
                        skipIf(pos, LEX_SEMICOLON);
                        break;
                    }
                    case LEX_LEFTHESIS:
                        checkCall(pos, false);
                        skipIf(pos, LEX_SEMICOLON);
                        break;
                    default:
                        ++pos;
                        break;
                    }
                    break;
                }
                case LEX_INC:
                case LEX_DEC:
                {
                    ++pos;
                    const IT::IDDATATYPE vt = resolveVarAt(pos);
                    if (vt != IT::UNKNOWN && vt != IT::NUM)
                        addErr(703, sn);
                    ++pos;
                    skipIf(pos, LEX_SEMICOLON);
                    break;
                }
                case LEX_PRINT:
                    pos += 2;
                    parseExpr(pos);
                    skipIf(pos, LEX_RIGHTHESIS);
                    skipIf(pos, LEX_SEMICOLON);
                    break;
                case LEX_READ:
                {
                    pos += 2;
                    const IT::IDDATATYPE vt = resolveVarAt(pos);
                    if (vt != IT::UNKNOWN && vt != IT::NUM && vt != IT::SYMB)
                        addErr(703, sn);
                    ++pos;
                    skipIf(pos, LEX_RIGHTHESIS);
                    skipIf(pos, LEX_SEMICOLON);
                    break;
                }
                case LEX_RETURN:
                    ++pos;
                    if (pos < lt.size && lt.table[pos].lexema == LEX_SEMICOLON)
                    {
                        if (curFuncRet != IT::UNKNOWN)
                            addErr(709, sn);
                        ++pos;
                    }
                    else
                    {
                        const IT::IDDATATYPE rt = parseExpr(pos);
                        if (curFuncRet == IT::UNKNOWN)
                            addErr(709, sn);
                        if (curFuncRet != IT::UNKNOWN && rt != IT::UNKNOWN && rt != curFuncRet)
                            addErr(710, sn);
                        skipIf(pos, LEX_SEMICOLON);
                    }
                    guaranteedReturn = true;
                    break;
                case LEX_BREAK:
                case LEX_CONTINUE:
                    if (whileDepth <= 0)
                        addErr(712, sn);
                    ++pos;
                    skipIf(pos, LEX_SEMICOLON);
                    break;
                case LEX_IF:
                {
                    ++pos;
                    const IT::IDDATATYPE cond = parseExpr(pos);
                    if (cond != IT::UNKNOWN && cond != IT::LOGIC)
                        addErr(705, sn);

                    const bool thenRet = parseBlock(pos, true);
                    bool elseRet = false;
                    if (pos < lt.size && lt.table[pos].lexema == LEX_ELSE)
                    {
                        ++pos;
                        elseRet = parseBlock(pos, true);
                        if (thenRet && elseRet)
                            guaranteedReturn = true;
                    }
                    break;
                }
                case LEX_WHILE:
                {
                    ++pos;
                    const IT::IDDATATYPE cond = parseExpr(pos);
                    if (cond != IT::UNKNOWN && cond != IT::LOGIC)
                        addErr(705, sn);

                    ++whileDepth;
                    parseBlock(pos, true);
                    --whileDepth;
                    break;
                }
                default:
                    ++pos;
                    break;
                }
            }

            skipIf(pos, LEX_BRACELET);

            if (pushNewScope)
                blocks.pop_back();

            return guaranteedReturn;
        }

        void run()
        {
            int pos = 0;
            while (pos < lt.size && lt.table[pos].lexema != LEX_EOF)
            {
                if (lt.table[pos].lexema != LEX_FUNC)
                {
                    ++pos;
                    continue;
                }

                ++pos;
                IT::IDDATATYPE retType = IT::UNKNOWN;
                if (pos < lt.size && lt.table[pos].lexema == LEX_TYPE)
                {
                    retType = static_cast<IT::IDDATATYPE>(lt.table[pos].op);
                    ++pos;
                }

                const int namePos = pos;
                const int funcSn = lt.table[namePos].sn;
                const int fIdx = lt.table[namePos].idxTi;
                const std::string fname = (fIdx >= 0 && fIdx < idt.size) ? idt.table[fIdx].id : "";
                pos += 2;

                blocks.clear();
                blocks.push_back({});
                claimedItIndices.clear();
                if (fIdx >= 0)
                    claimedItIndices.push_back(fIdx);

                std::vector<IT::IDDATATYPE> paramTypes;
                while (pos < lt.size && lt.table[pos].lexema != LEX_RIGHTHESIS)
                {
                    if (lt.table[pos].lexema == LEX_COMMA)
                    {
                        ++pos;
                        continue;
                    }
                    if (lt.table[pos].lexema == LEX_TYPE && pos + 1 < lt.size && lt.table[pos + 1].lexema == LEX_ID)
                    {
                        const IT::IDDATATYPE pType = static_cast<IT::IDDATATYPE>(lt.table[pos].op);
                        const int pPos = pos + 1;
                        const int pIdx = lt.table[pPos].idxTi;
                        const std::string pname = (pIdx >= 0 && pIdx < idt.size) ? idt.table[pIdx].id : "";
                        paramTypes.push_back(pType);

                        if (findLocal(pname) != nullptr)
                        {
                            addErr(700, lt.table[pPos].sn, pname.c_str());
                        }
                        else
                        {
                            if (pIdx >= 0 && pIdx < idt.size)
                            {
                                idt.table[pIdx].iddatatype = pType;
                                idt.table[pIdx].idtype = IT::P;
                                claimedItIndices.push_back(pIdx);
                            }
                            blocks[0].push_back({ pname, pType, pIdx });
                        }
                        pos += 2;
                    }
                    else
                    {
                        ++pos;
                    }
                }
                skipIf(pos, LEX_RIGHTHESIS);

                const int existingIdx = findFunc(fname);
                if (fname == "main")
                {
                    if (retType != IT::UNKNOWN || !paramTypes.empty())
                        addErr(715, funcSn);
                }
                if (fname != "main" && existingIdx >= 0)
                    addErr(funcs[existingIdx].isStdlib ? 701 : 700, funcSn, fname.c_str());

                if (existingIdx < 0)
                    funcs.push_back({ fname, retType, paramTypes, false, false, fIdx });

                curFuncName = fname;
                curFuncRet = retType;
                const bool allPathsReturn = parseBlock(pos, false);

                if (retType != IT::UNKNOWN && fname != "main" && !allPathsReturn)
                    addErr(708, funcSn, fname.c_str());
            }
        }
    };

    bool Run(LT::LexTable& lextable, IT::IdTable& idtable, Error::ERROR_LIST& errors)
    {
        Analyzer analyzer(lextable, idtable, errors);
        analyzer.run();
        return errors.size == 0;
    }
}
