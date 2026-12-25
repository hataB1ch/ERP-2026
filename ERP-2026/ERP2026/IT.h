#pragma once
#include <string>

#define ID_MAXSIZE      12
#define TI_MAXSIZE      4096
#define TI_INT_DEFAULT  0
#define TI_STR_DEFAULT  0
#define TI_NULLIDX      -1
#define TI_STR_MAXSIZE  32767
#define TI_NUM_MAX      32767

namespace IT
{
    enum IDDATATYPE { UNKNOWN = 0, NUM = 1, SYMB = 2, LOGIC = 3, TEXT = 4 };
    enum IDTYPE     { V = 1, F = 2, P = 3, L = 4 };

    struct Entry
    {
        int idxfirstLE = TI_NULLIDX;
        std::string id;
        std::string scope = "global";
        IDDATATYPE iddatatype = UNKNOWN;
        IDTYPE idtype = L;

        struct
        {
            short vnum = TI_INT_DEFAULT;
            unsigned char vsymb = 0;
            bool vlogic = false;
            std::string vtext;
        } value;
    };

    struct IdTable
    {
        int maxsize;
        int size;
        Entry* table;
    };

    IdTable Create(int size);
    void Add(IdTable& idtable, const Entry& entry);
    Entry GetEntry(IdTable& idtable, int n);
    int IsId(IdTable& idtable, const std::string& id, const std::string& scope);
    void Delete(IdTable& idtable);
};
