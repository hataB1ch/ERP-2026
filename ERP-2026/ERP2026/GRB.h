#pragma once
#include "Error.h"

typedef short GRBALPHABET;

namespace GRB
{
    struct Rule
    {
        GRBALPHABET nn;
        int iderror;
        short size;

        struct Chain
        {
            short size;
            GRBALPHABET* nt;

            Chain() { size = 0; nt = nullptr; }
            Chain(short psize, GRBALPHABET s, ...);

            char* getCChain(char* b) const;
            static GRBALPHABET T(char t) { return GRBALPHABET(static_cast<unsigned char>(t)); }
            static GRBALPHABET N(char n) { return -GRBALPHABET(static_cast<unsigned char>(n)); }
            static bool isT(GRBALPHABET s) { return s > 0; }
            static bool isN(GRBALPHABET s) { return !isT(s); }
            static char alphabet_to_char(GRBALPHABET s) { return isT(s) ? char(s) : char(-s); }
        }* chains;

        Rule() { nn = 0x00; iderror = 0; size = 0; chains = nullptr; }
        Rule(GRBALPHABET pnn, int piderror, short psize, Chain c, ...);

        char* getCRule(char* b, short nchain) const;
        short getNextChain(GRBALPHABET t, Rule::Chain& pchain, short j) const;
    };

    struct Greibach
    {
        short size;
        GRBALPHABET startN;
        GRBALPHABET stbottomT;
        Rule* rules;

        Greibach() { size = 0; startN = 0; stbottomT = 0; rules = nullptr; }
        Greibach(GRBALPHABET pstartN, GRBALPHABET pstbottomT, short psize, Rule r, ...);

        short getRule(GRBALPHABET pnn, Rule& prule) const;
        Rule getRule(short n) const;
    };

    Greibach getGreibach();
};
