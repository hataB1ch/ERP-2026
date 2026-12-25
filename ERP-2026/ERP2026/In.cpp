#include "In.h"
#include "Error.h"
#include <fstream>

namespace In
{
    IN getin(wchar_t infile[])
    {
        IN in;
        in.size = 0;
        in.lines = 0;
        in.ignor = 0;

        int table[256] = IN_CODE_TABLE;
        for (int i = 0; i < 256; i++)
            in.code[i] = table[i];

        std::ifstream fin(infile, std::ios::binary);
        if (!fin.is_open())
            throw ERROR_THROW(110);

        in.text = new unsigned char[IN_MAX_LEN_TEXT];

        int pos = 0;
        unsigned char ch = 0;
        while (pos < IN_MAX_LEN_TEXT - 1 && fin.read((char*)&ch, 1))
        {
            switch (in.code[ch])
            {
            case IN::I:
                in.ignor++;
                break;
            case IN::T:
            case IN::F:
            default:
                in.text[pos++] = ch;
                in.size++;
                if (ch == IN_CODE_ENDL)
                    in.lines++;
                break;
            }
        }

        if (in.size > 0 && in.text[pos - 1] != IN_CODE_ENDL)
            in.lines++;

        in.text[pos] = '\0';
        fin.close();

        return in;
    }

    void Delete(IN& in)
    {
        delete[] in.text;
        in.text = nullptr;
        in.size = 0;
    }
};
