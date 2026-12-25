#pragma once
#include <string>
#include "In.h"
#include "Error.h"

namespace Out
{
    void writeout(wchar_t outfile[], In::IN in);
    void writeasm(wchar_t outfile[], const std::string& code);
    void writeerror(wchar_t outfile[], Error::ERROR error);
};
