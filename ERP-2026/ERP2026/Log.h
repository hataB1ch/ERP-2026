#pragma once
#include <fstream>
#include <ostream>
#include "In.h"
#include "Parm.h"
#include "Error.h"
#include "LT.h"
#include "IT.h"

namespace Log
{
    struct LOG
    {
        wchar_t logfile[PARM_MAX_SIZE];
        std::ofstream* stream;
    };

    static const LOG INITLOG{ L"", nullptr };
    LOG getlog(wchar_t logfile[]);
    void WriteLine(LOG log, const char* c, ...);
    void WriteLine(LOG log, const wchar_t* c, ...);
    void WriteLog(LOG log);
    void WriteParm(LOG log, Parm::PARM parm);
    void WriteIn(LOG log, In::IN in);
    void WriteError(LOG log, Error::ERROR error);
    void WriteErrors(LOG log, const Error::ERROR_LIST& errors);
    void Close(LOG& log);
    void WriteLT(LOG log, LT::LexTable& lextable, const char* title = "---- Таблица лексем ------");
    void WriteIT(LOG log, IT::IdTable& idtable);
    void PrintLT(std::ostream& out, LT::LexTable& lextable, const char* title = "---- Таблица лексем ------");
    void PrintIT(std::ostream& out, IT::IdTable& idtable);
};
