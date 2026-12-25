#include <iostream>
#include <locale>

#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "Norm.h"
#include "Out.h"
#include "LT.h"
#include "IT.h"
#include "Lex.h"
#include "GRB.h"
#include "MFST.h"
#include "Sem.h"
#include "Poliz.h"
#include "Gen.h"

static void reportStage(Log::LOG log, bool silent, const char* msg, int errCount = -1)
{
    Log::WriteLine(log, msg, "");
    if (!silent)
    {
        std::cout << msg;
        if (errCount >= 0)
            std::cout << " (количество: " << errCount << ")";
        std::cout << std::endl;
    }
}

int run_Application(int argc, _TCHAR* argv[])
{
    Log::LOG log = Log::INITLOG;
    Parm::PARM parm{};
    In::IN in{};
    LT::LexTable lextable = LT::Create(LT_MAXSIZE);
    IT::IdTable  idtable = IT::Create(TI_MAXSIZE);
    Error::ERROR_LIST errors;
    int exitCode = 0;

    try
    {
        parm = Parm::getparm(argc, argv);
        if (parm.help)
        {
            Parm::printHelp();
            LT::Delete(lextable);
            IT::Delete(idtable);
            return 0;
        }

        log = Log::getlog(parm.log);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);

        in = In::getin(parm.in);
        Log::WriteIn(log, in);

        Norm::RemoveExtraSpaces(in);
        Lexer::Run(lextable, idtable, in, errors);

        Log::WriteLT(log, lextable);
        Log::WriteIT(log, idtable);

        if (parm.lex && !parm.silent)
        {
            Log::PrintLT(std::cout, lextable);
            Log::PrintIT(std::cout, idtable);
        }

        if (errors.size > 0)
        {
            Log::WriteErrors(log, errors);
            reportStage(log, parm.silent, "Лексический анализ завершен с ошибками", errors.size);
            exitCode = 1;
        }
        else
        {
            reportStage(log, parm.silent, "Лексический анализ завершен успешно");

            LEX::LEX lex{ lextable, idtable };
            MFST::Mfst mfst(lex, GRB::getGreibach());
            std::ostream* traceOut = (parm.syntax && log.stream != nullptr && log.stream->is_open()) ? log.stream : nullptr;
            if (traceOut != nullptr)
            {
                Log::WriteLine(log, "---- Протокол синтаксического анализа (MFST) ------", "");
                MFST_TRACE_START(*traceOut);
            }

            if (mfst.start(traceOut))
            {
                mfst.savededucation();
                if (traceOut != nullptr)
                    mfst.printrules(traceOut);
                reportStage(log, parm.silent, "Синтаксический анализ завершен успешно");

                if (!Sem::Run(lextable, idtable, errors))
                {
                    Log::WriteErrors(log, errors);
                    reportStage(log, parm.silent, "Семантический анализ завершен с ошибками", errors.size);
                    exitCode = 1;
                }
                else
                {
                    reportStage(log, parm.silent, "Семантический анализ завершен успешно");

                    std::ostream* polizLog = (parm.poliz && log.stream != nullptr && log.stream->is_open()) ? log.stream : nullptr;
                    std::ostream* polizCon = (parm.poliz && !parm.silent) ? &std::cout : nullptr;
                    if (!Poliz::Run(lextable, idtable, polizLog, polizCon))
                    {
                        reportStage(log, parm.silent, "Преобразование выражений в ПОЛИЗ завершено с ошибками");
                        exitCode = 1;
                    }
                    else
                    {
                        reportStage(log, parm.silent, "Преобразование выражений в ПОЛИЗ завершено успешно");
                        Log::WriteLT(log, lextable, "---- Таблица лексем после ПОЛИЗ ------");
                        if (parm.poliz && !parm.silent)
                            Log::PrintLT(std::cout, lextable, "---- Таблица лексем после ПОЛИЗ ------");

                        std::string asmCode;
                        if (!Gen::Run(lextable, idtable, asmCode))
                        {
                            reportStage(log, parm.silent, "Генерация кода завершена с ошибками");
                            exitCode = 1;
                        }
                        else
                        {
                            Out::writeasm(parm.out, asmCode);
                            reportStage(log, parm.silent, "Генерация кода завершена успешно");
                        }
                    }
                }
            }
            else
            {
                Log::WriteLine(log, "---- Ошибки ------", "");
                Log::WriteError(log, mfst.getSyntaxError());
                reportStage(log, parm.silent, "Синтаксический анализ завершен с ошибками");
                exitCode = 1;
            }
        }

        Log::Close(log);
    }
    catch (Error::ERROR e)
    {
        Log::WriteError(log, e);
        Log::Close(log);
        exitCode = 1;
    }

    In::Delete(in);
    LT::Delete(lextable);
    IT::Delete(idtable);
    return exitCode;
}

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    return run_Application(argc, argv);
}
