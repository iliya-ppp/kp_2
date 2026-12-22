#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "calculations.h"
#include "modes.h"

/** @brief Считывает число. Возвращает 1 при успехе, 0 при ошибке формата */
static int read_pressure(double* x);

/** @brief Печатает среднее и число значений выше него или сообщение о пустом окне */
void print_statistics(FILE* out, const Dataset* data)
{
    double average = 0.0;

    if (stats_average(data, &average) != 0)
    {
        fprintf(out, "Статистика Q[11..37]: в окне нет данных.\n\n");
        return;
    }
    fprintf(out, "Анализ Q[11..37] (замеров: %d): среднее = %.4f, выше среднего: %d (%.2f%%)\n\n",
        stats_count(data), average, stats_above_average(data), stats_above_percent(data));
}

/** @brief Ручной ввод замеров с накоплением Q[] */
void run_keyboard_mode(Dataset* data)
{
    int i = 1;

    double x_input = 0.0;
    double q_output = 0.0;
    const char* state = "";

    data_clear(data);
    printf("\n--- Ручной ввод данных (максимум %d замеров, введите 0 для досрочного завершения) ---\n", N);
    while (i <= N)
    {
        printf("[%d/%d] Введите значение давления X (бар) или 0 для выхода: ", i, N);

        if (!read_pressure(&x_input))
        {
            printf("Ошибка: требуется числовое значение.\n\n");
            continue;
        }

        if (x_input == 0.0)
        {
            printf("Ручной ввод завершен пользователем.\n\n");
            break;
        }

        if (calculate(x_input, &q_output) != 0)
        {
            printf("Ошибка: давление должно быть в диапазоне от 1.0 до 12.0 бар.\n\n");
            continue;
        }

        data_add(data, i, q_output);
        state = get_state(q_output);

        printf("Q(%.2f) = %.4f | Статус: %s\n\n", x_input, q_output, state);
        i++;
    }

    print_statistics(stdout, data);
}

/** @brief Потоковая обработка замеров из файла с накоплением Q[] */
void run_file_mode(Dataset* data)
{
    char input_filename[256];
    int save_report = 0;
    FILE* in_file = NULL;
    FILE* out_file = NULL;

    int i = 1;
    int valid_records = 0;
    int scan_res = 0;

    double x_input = 0.0;
    double q_output = 0.0;
    const char* state = "";

    printf("Введите имя файла с данными (например, data.txt): ");
    if (scanf("%255s", input_filename) != 1)
    {
        clear_stdin();
        printf("Ошибка чтения имени файла.\n\n");
        return;
    }
    clear_stdin();

    in_file = fopen(input_filename, "r");
    if (in_file == NULL)
    {
        printf("Ошибка: не удалось открыть файл '%s'.\n\n", input_filename);
        return;
    }

    printf("Сохранить результаты в файл result.txt? (1 - да, 0 - нет): ");
    if (scanf("%d", &save_report) != 1)
    {
        save_report = 0;
    }
    clear_stdin();

    if (save_report == 1)
    {
        out_file = fopen("result.txt", "w");
        if (out_file == NULL)
        {
            printf("Ошибка: не удалось создать файл result.txt.\n\n");
            fclose(in_file);
            return;
        }
    }

    data_clear(data);
    printf("\n--- Потоковая обработка файла '%s' ---\n", input_filename);

    while (i <= N)
    {
        scan_res = fscanf(in_file, "%lf", &x_input);

        if (scan_res == EOF)
        {
            break;
        }

        if (scan_res != 1)
        {
            fscanf(in_file, "%*s");
            printf("[%d] Ошибка формата: некорректная запись в файле (пропущена)\n", i);
            if (out_file != NULL)
            {
                fprintf(out_file, "[%d] Ошибка формата: некорректная запись\n", i);
            }
            i++;
            continue;
        }

        if (calculate(x_input, &q_output) != 0)
        {
            printf("[%d] X = %.2f -> Ошибка: выход за диапазон [1.0; 12.0]\n", i, x_input);
            if (out_file != NULL)
            {
                fprintf(out_file, "[%d] X = %.2f -> Ошибка диапазона\n", i, x_input);
            }
            i++;
            continue;
        }

        valid_records++;

        data_add(data, i, q_output);
        state = get_state(q_output);

        printf("[%d] X = %.2f | Q(X) = %.4f | Статус: %s\n", i, x_input, q_output, state);
        if (out_file != NULL)
        {
            fprintf(out_file, "[%d] X = %.2f | Q(X) = %.4f | Статус: %s\n", i, x_input, q_output, state);
        }

        i++;
    }

    if (i == 1)
    {
        printf("Предупреждение: файл '%s' пуст.\n", input_filename);
    }
    else if (valid_records == 0)
    {
        printf("Предупреждение: в файле '%s' нет ни одного корректного замера.\n", input_filename);
    }
    else
    {
        printf("\nКраткая сводка: корректных замеров — %d.\n", valid_records);
        print_statistics(stdout, data);
        if (out_file != NULL)
        {
            print_statistics(out_file, data);
        }
    }

    if (fclose(in_file) == EOF)
    {
        printf("Ошибка закрытия входного файла.\n");
    }

    if (out_file != NULL)
    {
        if (fclose(out_file) == EOF)
        {
            printf("Ошибка при закрытии файла result.txt\n");
        }
        else
        {
            printf("Результаты сохранены в result.txt\n");
        }
    }

    printf("--- Обработка файла завершена ---\n\n");
}

/** @brief Пропускает остаток строки во входном потоке */
void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

/** @brief Читает давление и очищает остаток строки */
static int read_pressure(double* x)
{
    if (scanf("%lf", x) != 1)
    {
        clear_stdin();
        return 0;
    }
    clear_stdin();
    return 1;
}
