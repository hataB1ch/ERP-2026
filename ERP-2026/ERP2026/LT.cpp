#include "LT.h"
#include "Error.h"

namespace LT
{
    LexTable Create(int size)
    {
        if (size > 0)
        {
            LexTable lextable;
            lextable.maxsize = size;
            lextable.size = 0;
            lextable.table = new Entry[size];
            return lextable;
        }
        throw ERROR_THROW(130);
    }

    void Add(LexTable& lextable, const Entry& entry)
    {
        if (lextable.size < lextable.maxsize)
        {
            lextable.table[lextable.size] = entry;
            lextable.size++;
        }
        else
        {
            throw ERROR_THROW(130);
        }
    }

    Entry GetEntry(LexTable& lextable, int n)
    {
        if (n >= 0 && n < lextable.size)
            return lextable.table[n];

        Entry invalid;
        invalid.lexema = ' ';
        invalid.sn = -1;
        invalid.idxTi = LT_TI_NULLIDX;
        return invalid;
    }

    void Delete(LexTable& lextable)
    {
        delete[] lextable.table;
        lextable.table = nullptr;
        lextable.maxsize = 0;
        lextable.size = 0;
    }
}
