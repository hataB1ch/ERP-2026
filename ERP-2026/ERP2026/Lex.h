#pragma once
#include "LT.h"
#include "IT.h"
#include "In.h"
#include "Error.h"

namespace LEX
{
    struct LEX
    {
        LT::LexTable lextable;
        IT::IdTable idtable;
    };
}

namespace Lexer
{
    void Run(LT::LexTable& lextable, IT::IdTable& idtable, const In::IN& in, Error::ERROR_LIST& errors);
}
