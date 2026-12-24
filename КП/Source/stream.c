#define _CRT_SECURE_NO_WARNINGS   /* разрешает scanf и fopen в Visual Studio */
#include <stdio.h>
#include <string.h>
#include "input.h"

/** @brief Записывает результат одного замера в поток */
static void print_record(FILE* out, long number, double x, double q, ProcessState state)
{
    fprintf(out, "[%ld] X = %.2f | Q(X) = %.4f | Статус: %s\n",
        number, x, q, state_to_string(state));
}

FILE* open_input(const char* name)
{
    if (strcmp(name, "-") == 0)
    {
        return stdin;
    }
    return fopen(name, "r");
}

void close_file(FILE* file)
{
    if (file != NULL && file != stdin)
    {
        if (fclose(file) == EOF)
        {
            printf("Ошибка закрытия файла.\n");
        }
    }
}

void process_stream(FILE* in, FILE* report, const Settings* settings, int interactive)
{
    char word[64];
    char extra;
    double x = 0.0;
    double q = 0.0;
    ProcessState state;
    long number = 1;
    long valid = 0;
    long alarms = 0;

    for (;;)
    {
        if (interactive)
        {
            printf("[%ld] Введите давление X (бар) или 0 для выхода: ", number);
        }
        if (fscanf(in, "%63s", word) != 1)
        {
            break;
        }

        /* запись корректна, только если это число без лишних символов */
        if (sscanf(word, "%lf%c", &x, &extra) != 1)
        {
            printf("[%ld] Ошибка формата: '%s'\n", number, word);
            if (report != NULL)
            {
                fprintf(report, "[%ld] Ошибка формата: '%s'\n", number, word);
            }
        }
        else if (interactive && x == 0.0)
        {
            clear_stdin();
            break;
        }
        else if (calculate(x, settings->q0, &q) != 0)
        {
            printf("[%ld] X = %.2f: вне диапазона [1.0; 12.0]\n", number, x);
            if (report != NULL)
            {
                fprintf(report, "[%ld] X = %.2f: вне диапазона\n", number, x);
            }
        }
        else
        {
            state = get_state(q, settings);
            valid++;
            if (state != STATE_NORMAL)
            {
                alarms++;
            }
            if (!settings->only_alarms || state != STATE_NORMAL)
            {
                print_record(stdout, number, x, q, state);
                if (report != NULL)
                {
                    print_record(report, number, x, q, state);
                }
            }
        }
        number++;
    }

    if (ferror(in))
    {
        printf("Ошибка чтения данных.\n");
    }
    if (number == 1)
    {
        printf("Записей нет.\n");
    }
    printf("\nЗаписей: %ld, корректных: %ld, отклонений: %ld\n\n",
        number - 1, valid, alarms);
}

void run_file_mode(const Settings* settings)
{
    char name[NAME_SIZE];
    char report_name[NAME_SIZE];
    FILE* in = NULL;
    FILE* report = NULL;

    printf("Имя файла с данными (- для стандартного ввода): ");
    if (scanf("%255s", name) != 1)
    {
        return;
    }
    clear_stdin();

    in = open_input(name);
    if (in == NULL)
    {
        printf("Ошибка: не удалось открыть файл '%s'.\n\n", name);
        return;
    }

    printf("Имя файла отчёта (- если не нужен): ");
    if (scanf("%255s", report_name) == 1)
    {
        clear_stdin();
        if (strcmp(report_name, name) == 0 && strcmp(name, "-") != 0)
        {
            printf("Отчёт нельзя записать в файл с данными, он не создан.\n");
        }
        else if (strcmp(report_name, "-") != 0)
        {
            report = fopen(report_name, "w");
            if (report == NULL)
            {
                printf("Ошибка: не удалось создать отчёт, продолжаем без него.\n");
            }
        }
    }

    if (in == stdin)
    {
        printf("Вводите значения; конец ввода: Ctrl+Z и Enter.\n");
    }
    process_stream(in, report, settings, 0);

    if (in == stdin)
    {
        clearerr(stdin);
    }
    close_file(in);
    close_file(report);
}
