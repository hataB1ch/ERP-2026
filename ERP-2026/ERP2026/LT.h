#pragma once

#define LEXEMA_FIXSIZE   1
#define LT_MAXSIZE       16384
#define LT_TI_NULLIDX    -1

#define LEX_ID           'i'
#define LEX_LITERAL      'l'
#define LEX_TYPE         't'
#define LEX_FUNC         'f'
#define LEX_VAR          'v'
#define LEX_RETURN       'r'
#define LEX_IF           'j'
#define LEX_ELSE         'e'
#define LEX_WHILE        'w'
#define LEX_BREAK        'b'
#define LEX_CONTINUE     'u'
#define LEX_PRINT        'p'
#define LEX_READ         'd'
#define LEX_INC          'x'
#define LEX_DEC          'y'
#define LEX_AND          'a'
#define LEX_OR           'o'
#define LEX_NOT          'n'
#define LEX_BINOP        'm'
#define LEX_MINUS        '-'
#define LEX_CMP          'c'
#define LEX_ASSIGN       '='
#define LEX_SEMICOLON    ';'
#define LEX_COMMA        ','
#define LEX_LEFTHESIS    '('
#define LEX_RIGHTHESIS   ')'
#define LEX_LEFTBRACE    '{'
#define LEX_BRACELET     '}'
#define LEX_EOF          '$'
#define LEX_CALL         '@'
#define LEX_NOP          '#'

namespace LT
{
    struct Entry
    {
        char lexema = 0;
        int sn = 0;
        int idxTi = LT_TI_NULLIDX;
        char op = 0;
    };

    struct LexTable
    {
        int maxsize;
        int size;
        Entry* table;
    };

    LexTable Create(int size);
    void Add(LexTable& lextable, const Entry& entry);
    Entry GetEntry(LexTable& lextable, int n);
    void Delete(LexTable& lextable);
};
