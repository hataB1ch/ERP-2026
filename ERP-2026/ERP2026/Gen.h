#pragma once
#include <string>
#include "LT.h"
#include "IT.h"

namespace Gen
{
    bool Run(const LT::LexTable& lextable, const IT::IdTable& idtable, std::string& outAsm);
}
