#include "Error.h"
#include <cstdio>
#include <cstring>

namespace Error
{
    ERROR errors[ERROR_MAX_ENTRY] =
    {
        ERROR_ENTRY(0, "Недопустимый код ошибки"),
        ERROR_ENTRY(1, "Системный сбой"),
        ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5),
        ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),
        ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50),
        ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),
        ERROR_ENTRY(100, "Параметр -in должен быть задан"),
        ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102), ERROR_ENTRY_NODEF(103),
        ERROR_ENTRY(104, "Превышена длина входного параметра или указан неизвестный параметр"),
        ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107),
        ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),
        ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"),
        ERROR_ENTRY_NODEF(111),
        ERROR_ENTRY(112, "Ошибка при создании файла протокола (-log)"),
        ERROR_ENTRY(113, "Ошибка при создании выходного файла (-out)"),
        ERROR_ENTRY_NODEF(114), ERROR_ENTRY_NODEF(115), ERROR_ENTRY_NODEF(116),
        ERROR_ENTRY_NODEF(117), ERROR_ENTRY_NODEF(118), ERROR_ENTRY_NODEF(119),
        ERROR_ENTRY(120, "Недопустимый символ во входном файле"),
        ERROR_ENTRY(121, "Длина идентификатора превышает 12 символов"),
        ERROR_ENTRY(122, "Недопустимая лексема"),
        ERROR_ENTRY(123, "Неверная запись числового литерала"),
        ERROR_ENTRY(124, "Целочисленный литерал выходит за допустимый диапазон (0..32767)"),
        ERROR_ENTRY(125, "Незакрытый символьный литерал"),
        ERROR_ENTRY(126, "Некорректный символьный литерал"),
        ERROR_ENTRY(127, "Незакрытый строковый литерал"),
        ERROR_ENTRY(128, "Длина строкового литерала превышает 32 767 символов"),
        ERROR_ENTRY(129, "Использование необъявленного идентификатора"),
        ERROR_ENTRY(130, "Превышен лимит лексических ошибок или переполнение таблиц"),
        ERROR_ENTRY(131, "Идентификатор совпадает с ключевым словом"), ERROR_ENTRY_NODEF(132), ERROR_ENTRY_NODEF(133), ERROR_ENTRY_NODEF(134),
        ERROR_ENTRY_NODEF(135), ERROR_ENTRY_NODEF(136), ERROR_ENTRY_NODEF(137), ERROR_ENTRY_NODEF(138), ERROR_ENTRY_NODEF(139),
        ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
        ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),
        ERROR_ENTRY_NODEF100(200), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
        ERROR_ENTRY(600, "Неверная структура программы"),
        ERROR_ENTRY(601, "Отсутствует точка входа main"),
        ERROR_ENTRY(602, "Ошибка в заголовке подпрограммы"),
        ERROR_ENTRY(603, "Ошибка в списке параметров"),
        ERROR_ENTRY(604, "Ошибка в блоке (ожидалась '{' или '}')"),
        ERROR_ENTRY(605, "Ошибочная инструкция"),
        ERROR_ENTRY(606, "Ошибка в объявлении переменной"),
        ERROR_ENTRY(607, "Ошибка в выражении"),
        ERROR_ENTRY(608, "Ошибка в аргументах вызова"),
        ERROR_ENTRY(609, "Ошибка в условном операторе или цикле"),
        ERROR_ENTRY(610, "Ожидалась ';'"),
        ERROR_ENTRY(611, "Неожиданный конец программы"),
        ERROR_ENTRY(612, "Присутствует более одной функции main"),
        ERROR_ENTRY_NODEF(613),
        ERROR_ENTRY_NODEF(614), ERROR_ENTRY_NODEF(615),
        ERROR_ENTRY_NODEF(616), ERROR_ENTRY_NODEF(617), ERROR_ENTRY_NODEF(618), ERROR_ENTRY_NODEF(619),
        ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640),
        ERROR_ENTRY_NODEF10(650), ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680),
        ERROR_ENTRY_NODEF10(690),
        ERROR_ENTRY(700, "Повторное объявление идентификатора в области видимости"),
        ERROR_ENTRY(701, "Имя функции конфликтует с функцией стандартной библиотеки"),
        ERROR_ENTRY(702, "Несоответствие типов при присваивании или инициализации"),
        ERROR_ENTRY(703, "Недопустимые типы операндов в арифметической операции"),
        ERROR_ENTRY(704, "Недопустимые типы операндов в логической операции или сравнении"),
        ERROR_ENTRY(705, "Условие в операторе if или while должно иметь тип logic"),
        ERROR_ENTRY(706, "Неверное количество аргументов при вызове функции"),
        ERROR_ENTRY(707, "Несовпадение типа аргумента и формального параметра функции"),
        ERROR_ENTRY(708, "Функция не возвращает значение на всех путях выполнения"),
        ERROR_ENTRY(709, "Некорректное использование инструкции return"),
        ERROR_ENTRY(710, "Тип возвращаемого значения не совпадает с типом функции"),
        ERROR_ENTRY(711, "Деление или взятие остатка на литерал 0"),
        ERROR_ENTRY(712, "Использование break или continue вне цикла while"),
        ERROR_ENTRY(713, "Использование переменной вне области видимости блока"),
        ERROR_ENTRY(714, "Отсутствует точка входа main"),
        ERROR_ENTRY(715, "Функция main не должна иметь параметров и возвращаемого типа"),
        ERROR_ENTRY(716, "Вызов необъявленной функции или вызов функции до ее определения"),
        ERROR_ENTRY(717, "Превышен лимит семантических ошибок"),
        ERROR_ENTRY_NODEF(718), ERROR_ENTRY_NODEF(719),
        ERROR_ENTRY_NODEF10(720), ERROR_ENTRY_NODEF10(730), ERROR_ENTRY_NODEF10(740), ERROR_ENTRY_NODEF10(750),
        ERROR_ENTRY_NODEF10(760), ERROR_ENTRY_NODEF10(770), ERROR_ENTRY_NODEF10(780), ERROR_ENTRY_NODEF10(790),
        ERROR_ENTRY(800, "Переполнение целочисленного типа num или длины строки text"),
        ERROR_ENTRY(801, "Деление или взятие остатка на ноль"),
        ERROR_ENTRY(802, "Отрицательный показатель степени в функции pow"),
        ERROR_ENTRY(803, "Код символа вне допустимого диапазона 0..255 в функции sign"),
        ERROR_ENTRY(804, "Ошибка ввода данных"),
        ERROR_ENTRY_NODEF(805), ERROR_ENTRY_NODEF(806), ERROR_ENTRY_NODEF(807), ERROR_ENTRY_NODEF(808), ERROR_ENTRY_NODEF(809),
        ERROR_ENTRY_NODEF10(810), ERROR_ENTRY_NODEF10(820), ERROR_ENTRY_NODEF10(830), ERROR_ENTRY_NODEF10(840),
        ERROR_ENTRY_NODEF10(850), ERROR_ENTRY_NODEF10(860), ERROR_ENTRY_NODEF10(870), ERROR_ENTRY_NODEF10(880), ERROR_ENTRY_NODEF10(890),
        ERROR_ENTRY_NODEF100(900)
    };

    ERROR geterror(int id)
    {
        if (id < 0 || id >= ERROR_MAX_ENTRY)
            id = 0;

        return errors[id];
    }

    ERROR geterrorin(int id, int line, int col)
    {
        ERROR e = geterror(id);
        e.inext.line = line;
        e.inext.col = col;
        return e;
    }

    ERROR geterrorin(int id, int line, int col, const char* detail)
    {
        ERROR e = geterrorin(id, line, col);
        if (detail != nullptr && detail[0] != '\0')
        {
            const size_t len = strlen(e.message);
            if (len + 4 < ERROR_MAXSIZE_MESSAGE)
            {
                strcat_s(e.message, ERROR_MAXSIZE_MESSAGE, " (");
                strncat_s(e.message, ERROR_MAXSIZE_MESSAGE, detail, ERROR_MAXSIZE_MESSAGE - strlen(e.message) - 2);
                strcat_s(e.message, ERROR_MAXSIZE_MESSAGE, ")");
            }
        }
        return e;
    }

    const char* getcode(int id)
    {
        static char buf[16]{};
        switch (id)
        {
        case 100: return "T001";
        case 104: return "T002";
        case 110: return "T003";
        case 112: return "T004";
        case 113: return "T005";
        default: break;
        }
        switch (id / 100)
        {
        case 1:
            if (id >= 120 && id <= 131)
            {
                sprintf_s(buf, sizeof(buf), "L%03d", id - 119);
                return buf;
            }
            break;
        case 6:
            if (id >= 600 && id <= 612)
            {
                sprintf_s(buf, sizeof(buf), "P%03d", id - 599);
                return buf;
            }
            break;
        case 7:
            if (id >= 700 && id <= 717)
            {
                sprintf_s(buf, sizeof(buf), "S%03d", id - 699);
                return buf;
            }
            break;
        case 8:
            if (id >= 800 && id <= 804)
            {
                sprintf_s(buf, sizeof(buf), "R%03d", id - 799);
                return buf;
            }
            break;
        default:
            break;
        }
        sprintf_s(buf, sizeof(buf), "T%03d", id);
        return buf;
    }

    bool AddError(ERROR_LIST& list, const ERROR& err)
    {
        const bool isLex = (err.id >= 120 && err.id <= 131);
        const bool isSem = (err.id >= 700 && err.id <= 717);
        if (isLex || isSem)
        {
            if (list.limitReached)
                return false;

            if (list.errCount >= ERROR_MAX_LEX)
            {
                list.limitReached = true;
                const int overflowId = isLex ? 130 : 717;
                list.items[list.size++] = geterrorin(overflowId, err.inext.line, err.inext.col);
                return false;
            }
            ++list.errCount;
        }

        if (list.size < ERROR_MAX_LEX + 1)
            list.items[list.size++] = err;

        return true;
    }
}
