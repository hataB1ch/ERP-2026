#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static void writeBytes(HANDLE h, const char* buf, DWORD len)
{
    if (h == INVALID_HANDLE_VALUE || h == nullptr || len == 0)
        return;
    DWORD written = 0;
    WriteFile(h, buf, len, &written, nullptr);
}

static void writeStr(HANDLE h, const char* s)
{
    if (s == nullptr)
        return;
    DWORD len = 0;
    while (s[len] != '\0')
        ++len;
    writeBytes(h, s, len);
}

static int formatInt(int v, char* buf)
{
    char tmp[16]{};
    int pos = 0;
    unsigned int u = 0;
    if (v < 0)
        u = 0u - static_cast<unsigned int>(v);
    else
        u = static_cast<unsigned int>(v);

    if (u == 0)
    {
        tmp[pos++] = '0';
    }
    while (u > 0)
    {
        tmp[pos++] = static_cast<char>('0' + (u % 10u));
        u /= 10u;
    }

    int outPos = 0;
    if (v < 0)
        buf[outPos++] = '-';
    while (pos > 0)
        buf[outPos++] = tmp[--pos];
    buf[outPos] = '\0';
    return outPos;
}

static void failRuntime(int errId, const char* code, const char* msg)
{
    HANDLE err = GetStdHandle(STD_ERROR_HANDLE);
    char idBuf[16]{};
    formatInt(errId, idBuf);
    writeStr(err, "Ошибка ");
    writeStr(err, idBuf);
    writeStr(err, " [");
    writeStr(err, code);
    writeStr(err, "]: ");
    writeStr(err, msg);
    writeStr(err, "\r\n");
    ExitProcess(1);
}

static bool isSpaceChar(unsigned char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

extern "C"
{
    void __stdcall erp_init()
    {
        SetConsoleCP(1251);
        SetConsoleOutputCP(1251);
    }

    int __stdcall erp_chk_num(int v)
    {
        if (v < -32768 || v > 32767)
            failRuntime(800, "R001", "Переполнение целочисленного типа num");
        return v;
    }

    void __stdcall erp_err_div0()
    {
        failRuntime(801, "R002", "Деление или взятие остатка на ноль");
    }

    int __stdcall erp_abs(int x)
    {
        if (x <= -32768)
            failRuntime(800, "R001", "Переполнение целочисленного типа num в функции abs");
        return (x < 0) ? -x : x;
    }

    int __stdcall erp_pow(int a, int b)
    {
        if (b < 0)
            failRuntime(802, "R003", "Отрицательный показатель степени в функции pow");
        int res = 1;
        for (int i = 0; i < b; ++i)
        {
            res = res * a;
            if (res < -32768 || res > 32767)
                failRuntime(800, "R001", "Переполнение целочисленного типа num в функции pow");
        }
        return res;
    }

    int __stdcall erp_min(int a, int b)
    {
        return (a < b) ? a : b;
    }

    int __stdcall erp_max(int a, int b)
    {
        return (a > b) ? a : b;
    }

    int __stdcall erp_code(int c)
    {
        return c & 0xFF;
    }

    int __stdcall erp_sign(int n)
    {
        if (n < 0 || n > 255)
            failRuntime(803, "R004", "Код символа вне допустимого диапазона 0..255 в функции sign");
        return n;
    }

    int __stdcall erp_leng(const char* s)
    {
        if (s == nullptr)
            return 0;
        int len = 0;
        while (s[len] != '\0')
            ++len;
        return len;
    }

    const char* __stdcall erp_concat(const char* a, const char* b)
    {
        const int la = erp_leng(a);
        const int lb = erp_leng(b);
        if (la + lb > 32767)
            failRuntime(800, "R001", "Превышена максимальная длина строки text");
        char* dst = static_cast<char*>(HeapAlloc(GetProcessHeap(), 0, static_cast<SIZE_T>(la + lb + 1)));
        if (dst == nullptr)
            ExitProcess(1);
        for (int i = 0; i < la; ++i)
            dst[i] = a[i];
        for (int j = 0; j < lb; ++j)
            dst[la + j] = b[j];
        dst[la + lb] = '\0';
        return dst;
    }

    void __stdcall erp_print_num(int v)
    {
        char buf[16]{};
        const int n = formatInt(v, buf);
        writeBytes(GetStdHandle(STD_OUTPUT_HANDLE), buf, static_cast<DWORD>(n));
    }

    void __stdcall erp_print_symb(int c)
    {
        char ch = static_cast<char>(c & 0xFF);
        writeBytes(GetStdHandle(STD_OUTPUT_HANDLE), &ch, 1);
    }

    void __stdcall erp_print_logic(int v)
    {
        writeStr(GetStdHandle(STD_OUTPUT_HANDLE), (v != 0) ? "true" : "false");
    }

    void __stdcall erp_print_text(const char* s)
    {
        writeStr(GetStdHandle(STD_OUTPUT_HANDLE), s);
    }

    void __stdcall erp_println_num(int v)
    {
        erp_print_num(v);
        writeStr(GetStdHandle(STD_OUTPUT_HANDLE), "\r\n");
    }

    void __stdcall erp_println_symb(int c)
    {
        erp_print_symb(c);
        writeStr(GetStdHandle(STD_OUTPUT_HANDLE), "\r\n");
    }

    void __stdcall erp_println_logic(int v)
    {
        erp_print_logic(v);
        writeStr(GetStdHandle(STD_OUTPUT_HANDLE), "\r\n");
    }

    void __stdcall erp_println_text(const char* s)
    {
        erp_print_text(s);
        writeStr(GetStdHandle(STD_OUTPUT_HANDLE), "\r\n");
    }

    int __stdcall erp_read_num()
    {
        HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
        unsigned char ch = 0;
        DWORD rd = 0;

        bool gotChar = false;
        while (ReadFile(hIn, &ch, 1, &rd, nullptr) && rd == 1)
        {
            if (!isSpaceChar(ch))
            {
                gotChar = true;
                break;
            }
        }
        if (!gotChar)
            failRuntime(804, "R005", "Неожиданный конец ввода при чтении числа");

        bool neg = false;
        if (ch == '-' || ch == '+')
        {
            neg = (ch == '-');
            if (!ReadFile(hIn, &ch, 1, &rd, nullptr) || rd != 1)
                failRuntime(804, "R005", "Некорректный формат числа при вводе");
        }

        int digits = 0;
        int acc = 0;
        while (true)
        {
            if (isSpaceChar(ch))
                break;
            if (ch < '0' || ch > '9')
                failRuntime(804, "R005", "Некорректный формат числа при вводе");
            acc = acc * 10 + static_cast<int>(ch - '0');
            if (acc > 32768)
                failRuntime(804, "R005", "Введенное число вне диапазона типа num");
            ++digits;
            if (!ReadFile(hIn, &ch, 1, &rd, nullptr) || rd != 1)
                break;
        }

        if (digits == 0)
            failRuntime(804, "R005", "Некорректный формат числа при вводе");

        const int val = neg ? -acc : acc;
        if (val < -32768 || val > 32767)
            failRuntime(804, "R005", "Введенное число вне диапазона типа num");
        return val;
    }

    int __stdcall erp_read_symb()
    {
        HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
        unsigned char ch = 0;
        DWORD rd = 0;
        int result = 0;
        bool found = false;
        while (ReadFile(hIn, &ch, 1, &rd, nullptr) && rd == 1)
        {
            if (!isSpaceChar(ch))
            {
                result = static_cast<int>(ch);
                found = true;
                break;
            }
        }
        if (!found)
            failRuntime(804, "R005", "Неожиданный конец ввода при чтении символа");
        return result;
    }
}
