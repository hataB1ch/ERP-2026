#pragma once
#include <ostream>
#include "LT.h"
#include "IT.h"

namespace Poliz
{
    bool Run(LT::LexTable& lextable, const IT::IdTable& idtable, std::ostream* logOut = nullptr, std::ostream* consoleOut = nullptr);
}
