#include "Log.h"
#include "Error.h"
#include <iostream>
#include <cstdarg>
#include <ctime>
#include <string>
#include <iomanip>

namespace Log
{
    LOG getlog(wchar_t logfile[])
    {
        LOG log;
        wcscpy_s(log.logfile, PARM_MAX_SIZE, logfile);

        log.stream = new std::ofstream(logfile);
        if (!log.stream->is_open())
        {
            delete log.stream;
            log.stream = nullptr;
            throw ERROR_THROW(112);
        }

        return log;
    }

    void WriteLine(LOG log, const char* c, ...)
    {
        if (log.stream == nullptr || !log.stream->is_open()) return;

        va_list args;
        va_start(args, c);

        std::string result;
        const char* s = c;
        while (s != nullptr && s[0] != '\0')
        {
            result += s;
            s = va_arg(args, const char*);
        }
        va_end(args);

        *log.stream << result << std::endl;
    }

    void WriteLine(LOG log, const wchar_t* c, ...)
    {
        if (log.stream == nullptr || !log.stream->is_open()) return;

        va_list args;
        va_start(args, c);

        std::wstring wresult;
        const wchar_t* s = c;
        while (s != nullptr && s[0] != L'\0')
        {
            wresult += s;
            s = va_arg(args, const wchar_t*);
        }
        va_end(args);

        size_t converted = 0;
        char buf[2048];
        wcstombs_s(&converted, buf, sizeof(buf), wresult.c_str(), _TRUNCATE);

        *log.stream << buf << std::endl;
    }

    void WriteLog(LOG log)
    {
        time_t t = time(nullptr);
        struct tm ltm {};
        localtime_s(&ltm, &t);

        char buf[64];
        strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", &ltm);

        *log.stream << "---- Протокол ------ " << buf << " -----------------" << std::endl;
    }

    void WriteParm(LOG log, Parm::PARM parm)
    {
        char in[PARM_MAX_SIZE], out[PARM_MAX_SIZE], logf[PARM_MAX_SIZE];
        size_t c1, c2, c3;
        wcstombs_s(&c1, in, sizeof(in), parm.in, _TRUNCATE);
        wcstombs_s(&c2, out, sizeof(out), parm.out, _TRUNCATE);
        wcstombs_s(&c3, logf, sizeof(logf), parm.log, _TRUNCATE);

        *log.stream << "---- Параметры ------" << std::endl;
        *log.stream << "-log: " << logf << std::endl;
        *log.stream << "-out: " << out << std::endl;
        *log.stream << "-in: " << in << std::endl;
    }

    void WriteIn(LOG log, In::IN in)
    {
        *log.stream << "---- Исходные данные ------" << std::endl;
        *log.stream << "Количество символов: " << in.size << std::endl;
        *log.stream << "Проигнорировано    : " << in.ignor << std::endl;
        *log.stream << "Количество строк   : " << in.lines << std::endl;
    }

    static void printFormattedError(std::ostream& out, const char* code, const Error::ERROR& error)
    {
        out << "Ошибка " << error.id << " [" << code << "]";
        if (error.inext.line >= 0)
        {
            out << " Строка " << error.inext.line;
            if (error.inext.col >= 0)
                out << ", позиция " << error.inext.col;
        }
        out << ": " << error.message << std::endl;
    }

    void WriteError(LOG log, Error::ERROR error)
    {
        const char* code = Error::getcode(error.id);
        if (log.stream != nullptr && log.stream->is_open())
            printFormattedError(*log.stream, code, error);
        printFormattedError(std::cerr, code, error);
    }

    void WriteErrors(LOG log, const Error::ERROR_LIST& errors)
    {
        if (errors.size == 0) return;
        WriteLine(log, "---- Ошибки ------", "");
        for (int i = 0; i < errors.size; i++)
            WriteError(log, errors.items[i]);
    }

    void Close(LOG& log)
    {
        if (log.stream != nullptr)
        {
            log.stream->close();
            delete log.stream;
            log.stream = nullptr;
        }
    }

    void PrintLT(std::ostream& out, LT::LexTable& lextable, const char* title)
    {
        out << title << std::endl;
        int curr = -1;
        for (int i = 0; i < lextable.size; i++)
        {
            LT::Entry e = LT::GetEntry(lextable, i);
            if (e.sn != curr)
            {
                if (curr != -1) out << std::endl;
                curr = e.sn;
                out << std::right << std::setw(2) << std::setfill('0') << curr << " ";
            }
            out << e.lexema;
        }
        out << std::setfill(' ') << std::endl;
    }

    void PrintIT(std::ostream& out, IT::IdTable& idtable)
    {
        out << "---- Таблица идентификаторов ------" << std::endl;
        out << std::setfill(' ');
        for (int i = 0; i < idtable.size; i++)
        {
            IT::Entry e = IT::GetEntry(idtable, i);
            std::string dtype;
            switch (e.iddatatype)
            {
            case IT::NUM:   dtype = "NUM"; break;
            case IT::SYMB:  dtype = "SYMB"; break;
            case IT::LOGIC: dtype = "LOGIC"; break;
            case IT::TEXT:  dtype = "TEXT"; break;
            default:        dtype = (e.idtype == IT::F) ? "VOID" : "UNKN"; break;
            }

            out << std::setw(3) << i << ": " << std::setw(11) << e.id << " | "
                << std::setw(7) << dtype << " | ";
            switch (e.idtype)
            {
            case IT::V: out << "V"; break;
            case IT::F: out << "F"; break;
            case IT::P: out << "P"; break;
            case IT::L: out << "L"; break;
            }
            out << " | первое вхождение в ТЛ: " << e.idxfirstLE;
            if (e.idtype == IT::V || e.idtype == IT::L)
            {
                out << " | значение: ";
                switch (e.iddatatype)
                {
                case IT::NUM:   out << e.value.vnum; break;
                case IT::SYMB:  out << "'" << (e.value.vsymb ? std::string(1, (char)e.value.vsymb) : std::string()) << "'"; break;
                case IT::LOGIC: out << (e.value.vlogic ? "true" : "false"); break;
                case IT::TEXT:  out << "'" << e.value.vtext << "'"; break;
                default:        out << "?"; break;
                }
            }
            out << std::endl;
        }
    }

    void WriteLT(LOG log, LT::LexTable& lextable, const char* title)
    {
        if (log.stream != nullptr && log.stream->is_open())
            PrintLT(*log.stream, lextable, title);
    }

    void WriteIT(LOG log, IT::IdTable& idtable)
    {
        if (log.stream != nullptr && log.stream->is_open())
            PrintIT(*log.stream, idtable);
    }
};
