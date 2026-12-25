#include "Out.h"
#include "Error.h"
#include <fstream>

namespace Out
{
    void writeout(wchar_t outfile[], In::IN in)
    {
        std::ofstream fout(outfile, std::ios::binary);
        if (!fout.is_open())
            throw ERROR_THROW(113);

        for (int i = 0; i < in.size; i++) fout.put((char)in.text[i]);

        fout.close();
    }

    void writeasm(wchar_t outfile[], const std::string& code)
    {
        std::ofstream fout(outfile, std::ios::binary);
        if (!fout.is_open())
            throw ERROR_THROW(113);

        fout.write(code.data(), static_cast<std::streamsize>(code.size()));
        fout.close();
    }

    void writeerror(wchar_t outfile[], Error::ERROR error)
    {
        if (outfile[0] == L'\0') return;

        std::ofstream fout(outfile);
        if (fout.is_open())
        {
            fout << "Ошибка " << error.id << " [" << Error::getcode(error.id) << "]";
            if (error.inext.line >= 0)
                fout << " Строка " << error.inext.line << ", позиция " << error.inext.col;
            fout << ": " << error.message << std::endl;
            fout.close();
        }
    }
};
