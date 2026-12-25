#include "IT.h"
#include "Error.h"

namespace IT
{
    IdTable Create(int size)
    {
        if (size > 0)
        {
            IdTable idtable;
            idtable.maxsize = size;
            idtable.size = 0;
            idtable.table = new Entry[size];
            return idtable;
        }
        throw ERROR_THROW(130);
    }

    void Add(IdTable& idtable, const Entry& entry)
    {
        if (idtable.size < idtable.maxsize)
        {
            idtable.table[idtable.size] = entry;
            idtable.size++;
        }
        else
        {
            throw ERROR_THROW(130);
        }
    }

    Entry GetEntry(IdTable& idtable, int n)
    {
        if (n >= 0 && n < idtable.size)
            return idtable.table[n];

        Entry invalid;
        invalid.id = "";
        invalid.iddatatype = UNKNOWN;
        invalid.idtype = V;
        invalid.idxfirstLE = TI_NULLIDX;
        return invalid;
    }

    int IsId(IdTable& idtable, const std::string& id, const std::string& scope)
    {
        if (scope != "global")
        {
            for (int i = 0; i < idtable.size; i++)
            {
                if (idtable.table[i].id == id && idtable.table[i].scope == scope)
                    return i;
            }
        }
        for (int i = 0; i < idtable.size; i++)
        {
            if (idtable.table[i].id == id && idtable.table[i].scope == "global")
                return i;
        }
        return TI_NULLIDX;
    }

    void Delete(IdTable& idtable)
    {
        delete[] idtable.table;
        idtable.table = nullptr;
        idtable.size = 0;
        idtable.maxsize = 0;
    }
}
