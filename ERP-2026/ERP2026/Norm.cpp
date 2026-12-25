#include "Norm.h"

namespace Norm
{
    void RemoveExtraSpaces(In::IN& in)
    {
        int writePos = 0;
        char quote = 0;

        for (int readPos = 0; readPos < in.size; readPos++)
        {
            unsigned char ch = in.text[readPos];

            if (quote != 0)
            {
                in.text[writePos++] = ch;
                if (ch == (unsigned char)quote || ch == IN_CODE_ENDL)
                    quote = 0;
                continue;
            }

            switch (ch)
            {
            case '\'':
            case '\"':
                quote = (char)ch;
                in.text[writePos++] = ch;
                break;
            case '/':
                if (readPos + 1 < in.size && in.text[readPos + 1] == '/')
                {
                    readPos += 2;
                    while (readPos < in.size && in.text[readPos] != IN_CODE_ENDL)
                    {
                        if (in.code[in.text[readPos]] == In::IN::F)
                            in.text[writePos++] = in.text[readPos];
                        readPos++;
                    }
                    readPos--;
                }
                else
                {
                    in.text[writePos++] = ch;
                }
                break;
            case ' ':
            case '\t':
                if (writePos > 0 && in.text[writePos - 1] != ' ' && in.text[writePos - 1] != IN_CODE_ENDL)
                    in.text[writePos++] = ' ';
                break;
            case IN_CODE_ENDL:
                if (writePos > 0 && in.text[writePos - 1] == ' ')
                    writePos--;
                in.text[writePos++] = ch;
                break;
            default:
                in.text[writePos++] = ch;
                break;
            }
        }

        in.text[writePos] = '\0';
        in.size = writePos;
    }
}
