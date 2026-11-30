/* UTF-8 */
#include <stdio.h>
#include "stringfunc.h"
/*
   my_atoi — собственная замена atoi: строка -> целое число.
   atoi запрещена заданием (stdlib.h разрешён только для памяти).
   Пропускает пробелы, понимает знак + или -, затем читает цифры.
   Пример: "-123" -> -123, "456" -> 456.
*/
int my_atoi(char *str) 
{
    int result = 0;
    int sign = 1;
    int i = 0;

    while (str[i] == ' ' || str[i] == '\t') 
    {
        i++;
    }

    if (str[i] == '-') 
    {
        sign = -1;
        i++;
    } else if (str[i] == '+') 
    {
        i++;
    }

    while (str[i] >= '0' && str[i] <= '9') 
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    return sign * result;
}

/*
   is_number — проверяет, что строка — целое число (с необязательным
   знаком). Возвращает 1, если да, и 0, если нет.
   Решение: допускается не более 9 цифр, чтобы число гарантированно
   помещалось в int; более длинное число считается неверным параметром.0
*/
int is_number(char *str) 
{
    int i = 0;
    int digits = 0;

    if (str[0] == '\0') return 0;

    while (str[i] == ' ' || str[i] == '\t') 
    {
        i++;
    }

    if (str[i] == '-' || str[i] == '+') 
    {
        i++;
    }

    if (str[i] < '0' || str[i] > '9') 
    {
        return 0;
    }

    while (str[i] != '\0') 
    {
        if (str[i] < '0' || str[i] > '9') 
        {
            return 0;
        }
        digits++;
        i++;
    }

    if (digits > 9) return 0;

    return 1;
}

/*
   my_strcmp — сравнивает две строки побайтово.
   Возвращает 0, если строки равны, иначе не 0.
*/
int my_strcmp(char *s1, char *s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return (unsigned char)s1[i] - (unsigned char)s2[i];
        }
        i++;
    }
    return (unsigned char)s1[i] - (unsigned char)s2[i];
}

/*
   main — разбирает аргументы, выбирает маршрут, вызывает функцию.
   argc — число аргументов (вместе с именем программы),
   argv — сами аргументы. Пример: ./main 4/7 -3 < pushkin.txt

   Все сообщения об ошибках выводятся в stderr (через fputs),
   результат задач — в stdout.

   Маршруты варианта: 1, 2/1, 3/4, 4/7.
*/
int main(int argc, char *argv[]) {
    char *route;

    if (argc < 2) {
        printf("Используйте: ./main <маршрут> [параметр] < input > output\n");
        return EXIT_ARG_ERROR;
    }

    route = argv[1];

    /* Маршрут 1: частота символов (параметр не нужен) */
    if (my_strcmp(route, "1") == 0) {
        if (argc > 2) {
            printf("Ошибка: задача 1 не требует параметр\n");
            return EXIT_ARG_ERROR;
        }
        task_char_frequency();
        return EXIT_SUCCESS;
    }

    /* Маршрут 2/1: средняя длина слова (параметр не нужен) */
    if (my_strcmp(route, "2/1") == 0) {
        if (argc > 2) {
            printf("Ошибка: задача 2/1 не требует параметр\n");
            return EXIT_ARG_ERROR;
        }
        task_average_word_length();
        return EXIT_SUCCESS;
    }

    /* Маршрут 3/4: знаки препинания (параметр не нужен) */
    if (my_strcmp(route, "3/4") == 0) {
        if (argc > 2) {
            printf("Ошибка: задача 3/4 не требует параметр\n");
            return EXIT_ARG_ERROR;
        }
        task_count_punctuation();
        return EXIT_SUCCESS;
    }

    /* Маршрут 4/7: шифр Цезаря (нужен целый параметр — сдвиг) */
    if (my_strcmp(route, "4/7") == 0) {
        if (argc < 3) {
            printf("Ошибка: задача 4/7 требует параметр (целое число смещения)\n");
            printf("Используйте: ./main 4/7 <смещение> < input > output\n");
            return EXIT_ARG_ERROR;
        }
        if (argc > 3) {
            printf("Ошибка: задача 4/7 принимает только один параметр\n");
            return EXIT_ARG_ERROR;
        }
        if (!is_number(argv[2])) {
            printf("Ошибка: параметр должен быть целым числом (до 9 цифр)\n");
            return EXIT_PARAM_ERROR;
        }
        task_caesar_cipher(my_atoi(argv[2]));
        return EXIT_SUCCESS;
    }

    /* Неизвестный маршрут */
    printf("Ошибка: маршрут '%s' не входит в вариант студента\n", route);
    printf("Доступные маршруты: 1, 2/1, 3/4, 4/7\n");
    return EXIT_ROUTE_ERROR;
}