#pragma once

namespace FST
{
    struct RELATION
    {
        char symbol;
        int  nnode;

        RELATION(
            char c = 0x00,
            int ns = 0
        );
    };

    struct NODE
    {
        int       n_relation;
        RELATION* relations;

        NODE();
        NODE(
            int n,
            RELATION rel, ...
        );
    };

    struct FST
    {
        const char* string;
        int         position;
        int         nstates;
        NODE*       nodes;
        int*        rstates;

        FST(
            const char* s,
            int ns,
            NODE n, ...
        );
    };

    bool execute(FST& fst);
}
