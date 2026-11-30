/* ENCODING: UTF-8 */
#ifndef STRINGFUNC_H
#define STRINGFUNC_H

/* Коды завершения */
#define EXIT_SUCCESS 0
#define EXIT_READ_ERROR 1
#define EXIT_ARG_ERROR 2
#define EXIT_PARAM_ERROR 3
#define EXIT_ROUTE_ERROR 4

/* Прототипы функций для задач */

/* Задача 1: подсчёт частоты символов */
void task_char_frequency(void);

/* Задача 2/1: средняя длина слова */
void task_average_word_length(void);

/* Задача 3/4: подсчёт знаков препинания */
void task_count_punctuation(void);

/* Задача 4/7: шифр Цезаря */
void task_caesar_cipher(int shift);

#endif