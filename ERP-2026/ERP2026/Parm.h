#pragma once
#include <tchar.h>
#define PARM_IN               L"-in:"
#define PARM_OUT              L"-out:"
#define PARM_LOG              L"-log:"
#define PARM_LEX              L"-lex"
#define PARM_SYNTAX           L"-syntax"
#define PARM_POLIZ            L"-poliz"
#define PARM_SILENT           L"-silent"
#define PARM_HELP             L"-help"
#define PARM_MAX_SIZE         300
#define PARM_OUT_DEFAULT_EXT  L".asm"
#define PARM_LOG_DEFAULT_EXT  L".log"

namespace Parm
{
    struct PARM
    {
        wchar_t in[PARM_MAX_SIZE];
        wchar_t out[PARM_MAX_SIZE];
        wchar_t log[PARM_MAX_SIZE];
        bool lex;
        bool syntax;
        bool poliz;
        bool silent;
        bool help;
    };

    PARM getparm(int argc, _TCHAR* argv[]);
    void printHelp();
};
