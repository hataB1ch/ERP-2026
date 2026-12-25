#include "GRB.h"
#include <cstdarg>
#include <cstring>

#define GRB_ERROR_SERIES 600

namespace GRB
{
#define NS(n) Rule::Chain::N(n)
#define TS(n) Rule::Chain::T(n)

    Greibach greibach(
        NS('S'), TS('$'),
        18,
        // S: аксиома программы (последовательность подпрограмм)
        Rule(NS('S'), GRB_ERROR_SERIES + 0,
            1,
            Rule::Chain(2, TS('f'), NS('H'))
        ),
        // H: заголовок функции или процедуры
        Rule(NS('H'), GRB_ERROR_SERIES + 2,
            2,
            Rule::Chain(4, TS('t'), TS('i'), TS('('), NS('P')),
            Rule::Chain(3, TS('i'), TS('('), NS('P'))
        ),
        // P: список формальных параметров
        Rule(NS('P'), GRB_ERROR_SERIES + 3,
            2,
            Rule::Chain(2, TS(')'), NS('D')),
            Rule::Chain(3, TS('t'), TS('i'), NS('Q'))
        ),
        // Q: хвост списка параметров (после зап€той)
        Rule(NS('Q'), GRB_ERROR_SERIES + 3,
            2,
            Rule::Chain(4, TS(','), TS('t'), TS('i'), NS('Q')),
            Rule::Chain(2, TS(')'), NS('D'))
        ),
        // D: тело подпрограммы и переход к следующей
        Rule(NS('D'), GRB_ERROR_SERIES + 4,
            2,
            Rule::Chain(3, TS('{'), NS('N'), NS('Z')),
            Rule::Chain(2, TS('{'), NS('Z'))
        ),
        // Z: закрытие тела подпрограммы ('}' и опционально следующа€ S)
        Rule(NS('Z'), GRB_ERROR_SERIES + 4,
            2,
            Rule::Chain(2, TS('}'), NS('S')),
            Rule::Chain(1, TS('}'))
        ),
        // B: вложенный блок операторов if / else / while
        Rule(NS('B'), GRB_ERROR_SERIES + 4,
            2,
            Rule::Chain(3, TS('{'), NS('N'), TS('}')),
            Rule::Chain(2, TS('{'), TS('}'))
        ),
        // N: инструкции внутри блока (var, =, print, read, return, 
        // if, while, break, continue, inc/dec, вызов)
        Rule(NS('N'), GRB_ERROR_SERIES + 5,
            18,
            Rule::Chain(2, TS('v'), NS('V')),
            Rule::Chain(3, TS('i'), TS('('), NS('U')),
            Rule::Chain(4, TS('i'), TS('='), NS('E'), NS('T')),
            Rule::Chain(4, TS('i'), TS('('), TS(')'), NS('T')),
            Rule::Chain(3, TS('x'), TS('i'), NS('T')),
            Rule::Chain(3, TS('y'), TS('i'), NS('T')),
            Rule::Chain(5, TS('p'), TS('('), NS('E'), TS(')'), NS('T')),
            Rule::Chain(5, TS('d'), TS('('), TS('i'), TS(')'), NS('T')),
            Rule::Chain(3, TS('r'), NS('E'), NS('T')),
            Rule::Chain(2, TS('r'), NS('T')),
            Rule::Chain(2, TS('b'), NS('T')),
            Rule::Chain(2, TS('u'), NS('T')),
            Rule::Chain(4, TS('j'), NS('C'), NS('B'), NS('N')),
            Rule::Chain(3, TS('j'), NS('C'), NS('B')),
            Rule::Chain(6, TS('j'), NS('C'), NS('B'), TS('e'), NS('B'), NS('N')),
            Rule::Chain(5, TS('j'), NS('C'), NS('B'), TS('e'), NS('B')),
            Rule::Chain(4, TS('w'), NS('C'), NS('B'), NS('N')),
            Rule::Chain(3, TS('w'), NS('C'), NS('B'))
        ),
        // T: об€зательна€ ';' и продолжение списка инструкций
        Rule(NS('T'), GRB_ERROR_SERIES + 10,
            2,
            Rule::Chain(2, TS(';'), NS('N')),
            Rule::Chain(1, TS(';'))
        ),
        // V: объ€вление переменной (с инициализацией или без)
        Rule(NS('V'), GRB_ERROR_SERIES + 6,
            2,
            Rule::Chain(5, TS('t'), TS('i'), TS('='), NS('E'), NS('T')),
            Rule::Chain(3, TS('t'), TS('i'), NS('T'))
        ),
        // E: выражение (операнд, скобки, вызов, унарный -, not, inc/dec)
        Rule(NS('E'), GRB_ERROR_SERIES + 7,
            13,
            Rule::Chain(2, TS('-'), NS('E')),
            Rule::Chain(2, TS('n'), NS('E')),
            Rule::Chain(2, TS('x'), TS('i')),
            Rule::Chain(3, TS('x'), TS('i'), NS('M')),
            Rule::Chain(2, TS('y'), TS('i')),
            Rule::Chain(3, TS('y'), TS('i'), NS('M')),
            Rule::Chain(1, TS('l')),
            Rule::Chain(2, TS('l'), NS('M')),
            Rule::Chain(3, TS('('), NS('E'), NS('R')),
            Rule::Chain(1, TS('i')),
            Rule::Chain(2, TS('i'), NS('M')),
            Rule::Chain(3, TS('i'), TS('('), NS('L')),
            Rule::Chain(3, TS('i'), TS('('), NS('R'))
        ),
        // M: хвост выражени€ (бинарные операции и сравнени€)
        Rule(NS('M'), GRB_ERROR_SERIES + 7,
            5,
            Rule::Chain(2, TS('m'), NS('E')),
            Rule::Chain(2, TS('-'), NS('E')),
            Rule::Chain(2, TS('c'), NS('E')),
            Rule::Chain(2, TS('a'), NS('E')),
            Rule::Chain(2, TS('o'), NS('E'))
        ),
        // R: закрытие скобок в выражении
        Rule(NS('R'), GRB_ERROR_SERIES + 7,
            2,
            Rule::Chain(1, TS(')')),
            Rule::Chain(2, TS(')'), NS('M'))
        ),
        // C: условие оператора if / while
        Rule(NS('C'), GRB_ERROR_SERIES + 9,
            13,
            Rule::Chain(2, TS('-'), NS('E')),
            Rule::Chain(2, TS('n'), NS('E')),
            Rule::Chain(2, TS('x'), TS('i')),
            Rule::Chain(3, TS('x'), TS('i'), NS('M')),
            Rule::Chain(2, TS('y'), TS('i')),
            Rule::Chain(3, TS('y'), TS('i'), NS('M')),
            Rule::Chain(1, TS('l')),
            Rule::Chain(2, TS('l'), NS('M')),
            Rule::Chain(3, TS('('), NS('E'), NS('R')),
            Rule::Chain(1, TS('i')),
            Rule::Chain(2, TS('i'), NS('M')),
            Rule::Chain(3, TS('i'), TS('('), NS('L')),
            Rule::Chain(3, TS('i'), TS('('), NS('R'))
        ),
        // L: аргументы вызова функции внутри выражени€
        Rule(NS('L'), GRB_ERROR_SERIES + 8,
            13,
            Rule::Chain(3, TS('-'), NS('E'), NS('W')),
            Rule::Chain(3, TS('n'), NS('E'), NS('W')),
            Rule::Chain(3, TS('x'), TS('i'), NS('W')),
            Rule::Chain(4, TS('x'), TS('i'), NS('M'), NS('W')),
            Rule::Chain(3, TS('y'), TS('i'), NS('W')),
            Rule::Chain(4, TS('y'), TS('i'), NS('M'), NS('W')),
            Rule::Chain(2, TS('l'), NS('W')),
            Rule::Chain(3, TS('l'), NS('M'), NS('W')),
            Rule::Chain(4, TS('('), NS('E'), NS('R'), NS('W')),
            Rule::Chain(2, TS('i'), NS('W')),
            Rule::Chain(3, TS('i'), NS('M'), NS('W')),
            Rule::Chain(4, TS('i'), TS('('), NS('L'), NS('W')),
            Rule::Chain(4, TS('i'), TS('('), NS('R'), NS('W'))
        ),
        // W: хвост списка аргументов внутри выражени€
        Rule(NS('W'), GRB_ERROR_SERIES + 8,
            3,
            Rule::Chain(2, TS(','), NS('L')),
            Rule::Chain(1, TS(')')),
            Rule::Chain(2, TS(')'), NS('M'))
        ),
        // U: аргументы вызова-инструкции (оператор)
        Rule(NS('U'), GRB_ERROR_SERIES + 8,
            13,
            Rule::Chain(3, TS('-'), NS('E'), NS('O')),
            Rule::Chain(3, TS('n'), NS('E'), NS('O')),
            Rule::Chain(3, TS('x'), TS('i'), NS('O')),
            Rule::Chain(4, TS('x'), TS('i'), NS('M'), NS('O')),
            Rule::Chain(3, TS('y'), TS('i'), NS('O')),
            Rule::Chain(4, TS('y'), TS('i'), NS('M'), NS('O')),
            Rule::Chain(2, TS('l'), NS('O')),
            Rule::Chain(3, TS('l'), NS('M'), NS('O')),
            Rule::Chain(4, TS('('), NS('E'), NS('R'), NS('O')),
            Rule::Chain(2, TS('i'), NS('O')),
            Rule::Chain(3, TS('i'), NS('M'), NS('O')),
            Rule::Chain(4, TS('i'), TS('('), NS('L'), NS('O')),
            Rule::Chain(4, TS('i'), TS('('), NS('R'), NS('O'))
        ),
        // O: хвост списка аргументов вызова-инструкции
        Rule(NS('O'), GRB_ERROR_SERIES + 8,
            2,
            Rule::Chain(2, TS(','), NS('U')),
            Rule::Chain(2, TS(')'), NS('T'))
        )
    );

    Rule::Chain::Chain(short psize, GRBALPHABET s, ...)
    {
        nt = new GRBALPHABET[size = psize];
        if (psize > 0)
        {
            nt[0] = s;
            va_list args;
            va_start(args, s);
            for (short i = 1; i < psize; ++i)
                nt[i] = (GRBALPHABET)va_arg(args, int);
            va_end(args);
        }
    }

    Rule::Rule(GRBALPHABET pnn, int piderror, short psize, Chain c, ...)
    {
        nn = pnn;
        iderror = piderror;
        chains = new Chain[size = psize];
        if (psize > 0)
        {
            chains[0] = c;
            va_list args;
            va_start(args, c);
            for (short i = 1; i < size; ++i)
                chains[i] = va_arg(args, Chain);
            va_end(args);
        }
    }

    Greibach::Greibach(GRBALPHABET pstartN, GRBALPHABET pstbottomT, short psize, Rule r, ...)
    {
        startN = pstartN;
        stbottomT = pstbottomT;
        rules = new Rule[size = psize];
        if (psize > 0)
        {
            rules[0] = r;
            va_list args;
            va_start(args, r);
            for (short i = 1; i < size; ++i)
                rules[i] = va_arg(args, Rule);
            va_end(args);
        }
    }

    Greibach getGreibach()
    {
        return greibach;
    }

    short Greibach::getRule(GRBALPHABET pnn, Rule& prule) const
    {
        for (short k = 0; k < size; ++k)
        {
            if (rules[k].nn == pnn)
            {
                prule = rules[k];
                return k;
            }
        }
        return -1;
    }

    Rule Greibach::getRule(short n) const
    {
        if (n >= 0 && n < size)
            return rules[n];
        return Rule();
    }

    char* Rule::getCRule(char* b, short nchain) const
    {
        char bchain[200]{};
        b[0] = Chain::alphabet_to_char(nn);
        b[1] = '-';
        b[2] = '>';
        b[3] = 0x00;
        if (nchain >= 0 && nchain < size)
        {
            chains[nchain].getCChain(bchain);
            strcat_s(b, 205, bchain);
        }
        return b;
    }

    short Rule::getNextChain(GRBALPHABET t, Rule::Chain& pchain, short j) const
    {
        while (j < size && chains[j].nt[0] != t)
            ++j;
        if (j < size)
        {
            pchain = chains[j];
            return j;
        }
        return -1;
    }

    char* Rule::Chain::getCChain(char* b) const
    {
        for (short i = 0; i < size; ++i)
            b[i] = Chain::alphabet_to_char(nt[i]);
        b[size] = 0x00;
        return b;
    }
}
