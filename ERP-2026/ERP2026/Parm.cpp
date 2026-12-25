#include "Parm.h"
#include "Error.h"
#include <cwchar>
#include <iostream>

namespace Parm
{
    static bool parseKeyValue(const wchar_t* arg, const wchar_t* prefix, wchar_t dest[PARM_MAX_SIZE], bool& isSet)
    {
        const size_t plen = wcslen(prefix);
        if (wcsncmp(arg, prefix, plen) != 0)
            return false;
        const wchar_t* val = arg + plen;
        if (val[0] == L'\0')
            throw ERROR_THROW(104);
        wcscpy_s(dest, PARM_MAX_SIZE, val);
        isSet = true;
        return true;
    }

    static void setDefaultPath(wchar_t dest[PARM_MAX_SIZE], const wchar_t src[PARM_MAX_SIZE], const wchar_t* ext)
    {
        if (wcslen(src) + wcslen(ext) >= PARM_MAX_SIZE)
            throw ERROR_THROW(104);
        wcscpy_s(dest, PARM_MAX_SIZE, src);
        wcscat_s(dest, PARM_MAX_SIZE, ext);
    }

    PARM getparm(int argc, _TCHAR* argv[])
    {
        PARM parm{};
        parm.in[0] = L'\0';
        parm.out[0] = L'\0';
        parm.log[0] = L'\0';

        bool inSet = false;
        bool outSet = false;
        bool logSet = false;

        struct FlagOption
        {
            const wchar_t* name;
            bool* target;
        };

        FlagOption flags[] = {
            { PARM_LEX,    &parm.lex },
            { PARM_SYNTAX, &parm.syntax },
            { PARM_POLIZ,  &parm.poliz },
            { PARM_SILENT, &parm.silent },
            { PARM_HELP,   &parm.help }
        };

        for (int i = 1; i < argc; i++)
        {
            wchar_t* arg = argv[i];

            if (wcslen(arg) >= PARM_MAX_SIZE)
                throw ERROR_THROW(104);

            if (parseKeyValue(arg, PARM_IN, parm.in, inSet) ||
                parseKeyValue(arg, PARM_OUT, parm.out, outSet) ||
                parseKeyValue(arg, PARM_LOG, parm.log, logSet))
            {
                continue;
            }

            bool matched = false;
            for (size_t k = 0; k < sizeof(flags) / sizeof(flags[0]); ++k)
            {
                if (wcscmp(arg, flags[k].name) == 0)
                {
                    *flags[k].target = true;
                    matched = true;
                    break;
                }
            }
            if (!matched)
                throw ERROR_THROW(104);
        }

        if (parm.help)
            return parm;

        if (!inSet)
            throw ERROR_THROW(100);

        if (!outSet)
            setDefaultPath(parm.out, parm.in, PARM_OUT_DEFAULT_EXT);

        if (!logSet)
            setDefaultPath(parm.log, parm.in, PARM_LOG_DEFAULT_EXT);

        return parm;
    }

    void printHelp()
    {
        std::cout
            << "Транслятор ERP-2026\n"
            << "Использование:\n"
            << "  ERP2026.exe -in:<файл> [параметры]\n"
            << "Параметры:\n"
            << "  -in:<файл>    обязательный входной файл исходного кода (Windows-1251)\n"
            << "  -out:<файл>   выходной ассемблерный файл (по умолчанию <in>.asm)\n"
            << "  -log:<файл>   файл протокола (по умолчанию <in>.log)\n"
            << "  -lex          подробный вывод таблиц лексем и идентификаторов\n"
            << "  -syntax       вывод трассировки и правил синтаксического анализа (MFST)\n"
            << "  -poliz        вывод выражений и обратной польской записи (ПОЛИЗ)\n"
            << "  -silent       минимум вывода в консоль\n"
            << "  -help         вывод этой справки\n";
    }
};
