/* ENCODING: UTF-8 */
#include <stdio.h>
#include "stringfunc.h"

/*
   Решение по оформлению: вспомогательные функции ниже НЕ объявлены
   как static, потому что ключевое слово static не разбиралось на лекциях.
   Из main.c они не вызываются.

   Решение по кодировке (UTF-8):
   - латинская буква или цифра занимает 1 байт;
   - русская буква занимает 2 байта: первый байт 0xD0 или 0xD1,
     второй байт лежит в диапазоне 0x80..0xBF (байт-продолжение);
   - прочие многобайтовые символы (« » … — и т.д.) буквами не считаются.
*/

/* Максимум различных символов в таблице частот (задача 1) */
#define MAX_SYMBOLS 1024

/* ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ========== */

/* Буква: латинская или первый байт русской буквы в UTF-8 */
int is_letter(unsigned char c) 
{
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) 
    {
        return 1;
    }
    if (c == 0xD0 || c == 0xD1) 
    {
        return 1;
    }
    return 0;
}

/* Цифра: '0'..'9' */
int is_digit(unsigned char c) 
{
    return (c >= '0' && c <= '9');
}

/* Пробельный разделитель: пробел, табуляция, \n, \r */
int is_space(unsigned char c) 
{
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

/* Байт-продолжение многобайтового символа UTF-8 (биты 10xxxxxx) */
int is_utf8_continuation(unsigned char c) 
{
    return (c >= 0x80 && c <= 0xBF);
}

/*
   Знак препинания: не буква, не цифра, не пробельный.
   Байты-продолжения не считаем, иначе один символ « или …
   посчитался бы несколько раз (считаем только его первый байт).
*/
int is_punctuation(unsigned char c) 
{
    if (is_utf8_continuation(c)) 
    {
        return 0;
    }
    return (!is_letter(c) && !is_digit(c) && !is_space(c));
}

/* Сколько байт занимает символ UTF-8, судя по его первому байту */
int utf8_seq_len(unsigned char c) 
{
    if (c < 0x80) return 1;
    if (c >= 0xC0 && c <= 0xDF) return 2;
    if (c >= 0xE0 && c <= 0xEF) return 3;
    if (c >= 0xF0 && c <= 0xF7) return 4;
    return 1; /* некорректный байт — считаем одиночным */
}

/*
   Побайтовое сравнение двух символов (последовательностей байт).
   Возвращает <0, 0 или >0. Для UTF-8 такой порядок совпадает
   с порядком кодов символов.
*/
int compare_symbols(unsigned char *a, int len_a, unsigned char *b, int len_b) 
{
    int i;
    for (i = 0; i < len_a && i < len_b; i++) 
    {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }
    }
    return len_a - len_b;
}

/* ========== ЗАДАЧА 1 ========== */

/*
   Задача 1: подсчитать, сколько раз каждый символ встречается в тексте,
   и вывести таблицу частот.

   Символ = один символ UTF-8 (русская буква считается целиком, а не
   двумя байтами). Таблица хранится в трёх массивах: сами символы
   (до 4 байт каждый), их длины и счётчики.

   Порядок вывода: по возрастанию кода символа (побайтово).
   Формат строки: символ<TAB>количество.
   \n, \t, \r выводятся как два знака: \n, \t, \r.
*/
void task_char_frequency(void) 
{
    unsigned char symbols[MAX_SYMBOLS][4];
    int sym_len[MAX_SYMBOLS];
    int sym_cnt[MAX_SYMBOLS];
    int order[MAX_SYMBOLS];
    int used = 0;
    int c;
    int i, j, k, tmp;

    while ((c = getchar()) != EOF) 
    {
        unsigned char cur[4];
        int len = utf8_seq_len((unsigned char)c);
        int found = -1;

        /* Собираем весь символ: первый байт + байты-продолжения */
        cur[0] = (unsigned char)c;
        for (k = 1; k < len; k++) 
        {
            int next = getchar();
            if (next == EOF) 
            {
                len = k; /* файл оборвался посреди символа */
                break;
            }
            cur[k] = (unsigned char)next;
        }

        /* Ищем символ в таблице */
        for (j = 0; j < used; j++) 
        {
            if (compare_symbols(symbols[j], sym_len[j], cur, len) == 0) 
            {
                found = j;
                break;
            }
        }

        if (found >= 0) 
        {
            sym_cnt[found]++;
        } else if (used < MAX_SYMBOLS) 
        {
            for (k = 0; k < len; k++) 
            {
                symbols[used][k] = cur[k];
            }
            sym_len[used] = len;
            sym_cnt[used] = 1;
            used++;
        }
        /* Если таблица переполнена, новый символ пропускается */
    }

    /* Сортировка индексов пузырьком по возрастанию кода символа */
    for (i = 0; i < used; i++) 
    {
        order[i] = i;
    }
    for (i = 0; i < used - 1; i++) 
    {
        for (j = 0; j < used - 1 - i; j++) 
        {
            if (compare_symbols(symbols[order[j]], sym_len[order[j]],
                                symbols[order[j + 1]], sym_len[order[j + 1]]) > 0) 
                                {
                tmp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = tmp;
            }
        }
    }

    /* Вывод таблицы */
    for (i = 0; i < used; i++) 
    {
        int idx = order[i];

        if (sym_len[idx] == 1 && symbols[idx][0] == '\n') 
        {
            printf("\\n");
        } else if (sym_len[idx] == 1 && symbols[idx][0] == '\t') 
        {
            printf("\\t");
        } else if (sym_len[idx] == 1 && symbols[idx][0] == '\r') 
        {
            printf("\\r");
        } else {
            for (k = 0; k < sym_len[idx]; k++) 
            {
                putchar(symbols[idx][k]);
            }
        }
        printf("\t%d\n", sym_cnt[idx]);
    }
}

/* ========== ЗАДАЧА 2/1 ========== */

/*
   Задача 2/1: определить среднюю длину базового слова.

   Базовое слово — подряд идущие буквы и цифры. Длина считается
   в СИМВОЛАХ: русская буква (2 байта) = 1 символ.
   Если слов нет — выводится 0.000. Иначе среднее с тремя знаками
   после запятой (с округлением, формат %.3f).

   Алгоритм без буфера: идём по байтам и считаем сразу.
   - буква/цифра (первый байт символа): +1 к длине; если до этого
     мы были вне слова — началось новое слово;
   - байт-продолжение: пропускаем (он принадлежит уже учтённому символу);
   - любой другой байт: разделитель, слово закончилось.
*/
void task_average_word_length(void) 
{
    int in_word = 0;
    int total_len = 0;
    int word_count = 0;
    int c;

    while ((c = getchar()) != EOF) 
    {
        unsigned char uc = (unsigned char)c;

        if (is_letter(uc) || is_digit(uc)) 
        {
            if (!in_word) 
            {
                in_word = 1;
                word_count++;
            }
            total_len++;
        } else if (is_utf8_continuation(uc)) 
        {
            /* продолжение символа — ничего не меняем */
        } else {
            in_word = 0;
        }
    }

    if (word_count == 0) 
    {
        printf("0.000\n");
    } else {
        printf("%.3f\n", (double)total_len / word_count);
    }
}

/* ========== ЗАДАЧА 3/4 ========== */

/*
   Задача 3/4: подсчитать количество знаков препинания.

   Знак препинания: не буква, не цифра, не пробельный символ.
   Многобайтовый знак («, », …, —) считается один раз:
   учитывается только его первый байт.
   Вывод: одно целое число.
*/
void task_count_punctuation(void) 
{
    int count = 0;
    int c;

    while ((c = getchar()) != EOF) 
    {
        if (is_punctuation((unsigned char)c)) 
        {
            count++;
        }
    }

    printf("%d\n", count);
}

/* ========== ЗАДАЧА 4/7 ========== */

/*
   Алфавит для шифра: русский, 33 буквы, порядок как в словаре:
   а=0 б=1 в=2 г=3 д=4 е=5 ё=6 ж=7 ... я=32.
   Латинский: 26 букв, a=0 ... z=25.
   Заглавные и строчные сдвигаются отдельно, регистр сохраняется.

   UTF-8 строчные: а-е = D0 B0..B5, ё = D1 91, ж-п = D0 B6..BF,
                   р-я = D1 80..8F.
   UTF-8 заглавные: А-Е = D0 90..95, Ё = D0 81, Ж-П = D0 96..9F,
                    Р-Я = D0 A0..AF.
*/

/* Позиция строчной русской буквы (0..32) или -1, если это не она */
int get_lower_ru_pos(unsigned char b1, unsigned char b2) 
{
    if (b1 == 0xD1 && b2 == 0x91) return 6;
    if (b1 == 0xD0 && b2 >= 0xB0 && b2 <= 0xB5) return b2 - 0xB0;
    if (b1 == 0xD0 && b2 >= 0xB6 && b2 <= 0xBF) return b2 - 0xB6 + 7;
    if (b1 == 0xD1 && b2 >= 0x80 && b2 <= 0x8F) return b2 - 0x80 + 17;
    return -1;
}

/* Позиция заглавной русской буквы (0..32) или -1, если это не она */
int get_upper_ru_pos(unsigned char b1, unsigned char b2) 
{
    if (b1 == 0xD0 && b2 == 0x81) return 6;
    if (b1 == 0xD0 && b2 >= 0x90 && b2 <= 0x95) return b2 - 0x90;
    if (b1 == 0xD0 && b2 >= 0x96 && b2 <= 0x9F) return b2 - 0x96 + 7;
    if (b1 == 0xD0 && b2 >= 0xA0 && b2 <= 0xAF) return b2 - 0xA0 + 17;
    return -1;
}

/* По позиции (0..32) и регистру получить два байта русской буквы */
void pos_to_ru_bytes(int pos, int is_upper, unsigned char *out1, unsigned char *out2) 
{
    if (is_upper) 
    {
        if (pos == 6)               { *out1 = 0xD0; *out2 = 0x81; return; }
        if (pos >= 0 && pos <= 5)   { *out1 = 0xD0; *out2 = 0x90 + pos; return; }
        if (pos >= 7 && pos <= 16)  { *out1 = 0xD0; *out2 = 0x96 + (pos - 7); return; }
        if (pos >= 17 && pos <= 32) { *out1 = 0xD0; *out2 = 0xA0 + (pos - 17); return; }
    } else 
    {
        if (pos == 6)               { *out1 = 0xD1; *out2 = 0x91; return; }
        if (pos >= 0 && pos <= 5)   { *out1 = 0xD0; *out2 = 0xB0 + pos; return; }
        if (pos >= 7 && pos <= 16)  { *out1 = 0xD0; *out2 = 0xB6 + (pos - 7); return; }
        if (pos >= 17 && pos <= 32) { *out1 = 0xD1; *out2 = 0x80 + (pos - 17); return; }
    }
    *out1 = '?';
    *out2 = 0;
}

/*
   Задача 4/7: шифр Цезаря со сдвигом shift (может быть < 0 и > длины
   алфавита). Если сдвиг выходит за пределы алфавита, выполняется
   перенос по модулю длины алфавита (33 для русского, 26 для латинского).
   Цифры, пробелы, знаки и прочие символы выводятся без изменений.
*/
void task_caesar_cipher(int shift) 
{
    /* Сдвиги приводим к диапазону -32..32 заранее, чтобы не было переполнения */
    int shift_ru = shift % 33;
    int shift_lat = shift % 26;
    int c;

    while ((c = getchar()) != EOF) 
    {
        unsigned char uc = (unsigned char)c;

        if (uc == 0xD0 || uc == 0xD1) 
        {
            int c2 = getchar();
            unsigned char uc2;
            int pos;
            unsigned char o1, o2;

            if (c2 == EOF) 
            {
                putchar(uc); /* оборванный символ в конце файла */
                break;
            }
            uc2 = (unsigned char)c2;

            pos = get_lower_ru_pos(uc, uc2);
            if (pos >= 0) 
            {
                pos_to_ru_bytes((pos + shift_ru + 33) % 33, 0, &o1, &o2);
                putchar(o1);
                putchar(o2);
                continue;
            }

            pos = get_upper_ru_pos(uc, uc2);
            if (pos >= 0) 
            {
                pos_to_ru_bytes((pos + shift_ru + 33) % 33, 1, &o1, &o2);
                putchar(o1);
                putchar(o2);
                continue;
            }

            /* Не русская буква — выводим как есть */
            putchar(uc);
            putchar(uc2);

        } else if (uc >= 'A' && uc <= 'Z') 
        {
            putchar('A' + (uc - 'A' + shift_lat + 26) % 26);

        } else if (uc >= 'a' && uc <= 'z') 
        {
            putchar('a' + (uc - 'a' + shift_lat + 26) % 26);

        } else 
        {
            putchar(uc);
        }
    }
}