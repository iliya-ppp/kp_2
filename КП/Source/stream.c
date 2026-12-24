#define _CRT_SECURE_NO_WARNINGS   /* разрешает scanf и fopen в Visual Studio */
#include <stdio.h>
#include "input.h"

RecordStatus read_record(FILE* in, double* x)
{
    char symbol;
    RecordStatus status = RECORD_OK;
    int result = fscanf(in, "%lf", x);

    if (result == EOF)
    {
        return RECORD_END;
    }
    if (result != 1)
    {
        status = RECORD_BAD;
    }

    /* дочитываем строку: после числа допустимы только пробелы */
    while (fscanf(in, "%c", &symbol) == 1 && symbol != '\n')
    {
        if (symbol != ' ' && symbol != '\t' && symbol != '\r')
        {
            status = RECORD_BAD;
        }
    }
    return status;
}

/** @brief Вычисляет Q, выводит результат. Возвращает 1, если есть отклонение */
static int show_result(long number, double x, double q, const Settings* settings)
{
    ProcessState state = get_state(q, settings);

    if (!settings->only_alarms || state != STATE_NORMAL)
    {
        printf("[%ld] X = %.2f | Q(X) = %.4f | Статус: %s\n",
            number, x, q, state_to_string(state));
    }
    return state != STATE_NORMAL;
}

/** @brief Выводит итоги обработки */
static void print_summary(long total, long valid, long alarms)
{
    if (total == 0)
    {
        printf("Записей нет.\n");
    }
    printf("\nЗаписей: %ld, корректных: %ld, отклонений: %ld\n", total, valid, alarms);
}

void process_stream(FILE* in, const Settings* settings, int interactive)
{
    double x = 0.0;
    double q = 0.0;
    long total = 0;
    long valid = 0;
    long alarms = 0;
    RecordStatus status;

    for (;;)
    {
        if (interactive)
        {
            printf("Введите давление X (бар) или 0 для выхода: ");
        }

        status = read_record(in, &x);
        if (status == RECORD_END || (interactive && status == RECORD_OK && x == 0.0))
        {
            break;
        }
        total++;

        if (status == RECORD_BAD)
        {
            printf("[%ld] Ошибка формата записи\n", total);
        }
        else if (calculate(x, &q) != 0)
        {
            printf("[%ld] X = %.2f: вне диапазона [1.0; 12.0]\n", total, x);
        }
        else
        {
            valid++;
            alarms += show_result(total, x, q, settings);
        }
    }

    if (ferror(in))
    {
        printf("Ошибка чтения данных.\n");
    }
    print_summary(total, valid, alarms);
}

void run_file_mode(const Settings* settings)
{
    char name[NAME_SIZE];
    FILE* in;

    printf("Имя файла с данными: ");
    if (scanf("%255s", name) != 1)
    {
        return;
    }
    clear_stdin();

    in = fopen(name, "r");
    if (in == NULL)
    {
        printf("Ошибка: не удалось открыть файл '%s'.\n", name);
        return;
    }

    process_stream(in, settings, 0);

    if (fclose(in) == EOF)
    {
        printf("Ошибка закрытия файла.\n");
    }
}
