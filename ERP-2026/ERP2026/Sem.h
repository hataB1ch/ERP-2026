#pragma once
#include "LT.h"
#include "IT.h"
#include "Error.h"

namespace Sem
{
    bool Run(LT::LexTable& lextable, IT::IdTable& idtable, Error::ERROR_LIST& errors);
}
