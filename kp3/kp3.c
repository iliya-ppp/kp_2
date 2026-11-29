#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <math.h>

#define N 60

void clear_stdin(void);
/**
 * @brief Считывает и проверяет корректность ввода вещественного числа
 *
 * @param x Указатель на переменную для записи введенного давления
 * @return int 1 в случае успешного ввода числа, 0 при ошибке формата
 */
int read_pressure(double* x);
/**
 * @brief Вычисляет преобразованное показание Q(X) для мониторинга
 *
 * @param x Давление сырья (должно быть в диапазоне от 1.0 до 12.0 бар)
 * @param base_q0 Базовое значение Q0 (44.39)
 * @param result_q Указатель на переменную, куда будет записан результат Q(X)
 * @return int 0 в случае успеха, -1 в случае ошибки (выход за диапазон)
 */
int calculate(double x, double base_q0, double* result_q);
/**
 * @brief Проверяет выход показателя Q(X) за контрольные границы допуска
 *
 * @param q Расчетное значение показателя Q(X)
 * @param lcl Нижняя контрольная граница (LCL)
 * @param ucl Верхняя контрольная граница (UCL)
 * @return int 0 - в норме (NORMAL), 1 - ниже LCL (LOW), 2 - выше UCL (HIGH)
 */
int check_control(double q, double lcl, double ucl);
void print_menu(void);
int run_keyboard_mode(double base_q0, double min_allowed, double max_allowed);
int run_file_mode(double base_q0, double min_allowed, double max_allowed);

int main(void)
{
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");

    const double base_q0 = 44.39;
    const double min_allowed = base_q0 * 0.95;
    const double max_allowed = base_q0 * 1.05;
    int choice = -1;


    printf("=================================================================\n");
    printf("Программа мониторинга и статистического контроля давления сырья.\n");
    printf("Вариант 26: расчет Q(X) при X в [1.0; 12.0] бар, контроль\n");
    printf("допусков [%.4f; %.4f] и анализ подвыборки Q[11..37].\n", min_allowed, max_allowed);
    printf("=================================================================\n\n");

    do
    {
        print_menu();
        if (scanf("%d", &choice) != 1)
        {
            clear_stdin();
            printf("Ошибка: введите номер пункта меню (0, 1 или 2).\n\n");
            choice = -1;
            continue;
        }
        clear_stdin();

        switch (choice)
        {
        case 1:
            run_keyboard_mode(base_q0, min_allowed, max_allowed);
            break;
        case 2:
            run_file_mode(base_q0, min_allowed, max_allowed);
            break;
        case 0:
            printf("Завершение работы программы.\n");
            break;
        default:
            printf("Неизвестный пункт меню. Повторите выбор.\n\n");
            break;
        }
    } while (choice != 0);

    return 0;
}

void print_menu(void)
{
    printf("=== МЕНЮ ИНТЕРФЕЙСА ===\n");
    printf("1. Ввод значений давления с клавиатуры\n");
    printf("2. Чтение значений давления из файла\n");
    printf("0. Выход\n");
    printf("Выберите режим работы: ");
}

int run_file_mode(double base_q0, double min_allowed, double max_allowed)
{
    char input_filename[256];
    int save_report = 0;
    FILE* in_file = NULL;
    FILE* out_file = NULL;

    int i = 1;
    int valid_records = 0;
    int scan_res = 0;
    int status_code = 0;
    int control_state = 0;
    int sub_count = 0;
    int above_average_count = 0;

    double x_input = 0.0;
    double q_output = 0.0;
    double sub_sum = 0.0;
    double current_average = 0.0;
    double percentage = 0.0;
    const char* state_str = "";

    printf("Введите имя файла с данными (например, data.txt): ");
    if (scanf("%255s", input_filename) != 1)
    {
        clear_stdin();
        printf("Ошибка чтения имени файла.\n\n");
        return 1;
    }
    clear_stdin();

    in_file = fopen(input_filename, "r");
    if (in_file == NULL)
    {
        printf("Ошибка: не удалось открыть файл '%s'.\n\n", input_filename);
        return 1;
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
            return 1;
        }
    }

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

        status_code = calculate(x_input, base_q0, &q_output);
        if (status_code != 0)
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

        if (i >= 11 && i <= 37)
        {
            sub_count++;
            sub_sum += q_output;
            current_average = sub_sum / sub_count;
            if (q_output > current_average)
            {
                above_average_count++;
            }
        }

        control_state = check_control(q_output, min_allowed, max_allowed);
        if (control_state == 0)
        {
            state_str = "NORMAL";
        }
        else if (control_state == 1)
        {
            state_str = "LOW (ниже LCL)";
        }
        else
        {
            state_str = "HIGH (выше UCL)";
        }

        printf("[%d] X = %.2f | Q(X) = %.4f | Статус: %s\n", i, x_input, q_output, state_str);
        if (out_file != NULL)
        {
            fprintf(out_file, "[%d] X = %.2f | Q(X) = %.4f | Статус: %s\n", i, x_input, q_output, state_str);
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
        if (sub_count > 0)
        {
            percentage = ((double)above_average_count / sub_count) * 100.0;
            printf("Анализ Q[11..37] (замеров: %d): среднее = %.4f, выше среднего: %d (%.2f%%)\n",
                sub_count, current_average, above_average_count, percentage);
        }
        else
        {
            printf("Анализ Q[11..37]: в файле менее 11 корректных замеров, подвыборка пуста.\n");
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
    return 0;
}

int run_keyboard_mode(double base_q0, double min_allowed, double max_allowed)
{
    int i = 1;
    int status_code = 0;
    int control_state = 0;
    int sub_count = 0;
    int above_average_count = 0;

    double x_input = 0.0;
    double q_output = 0.0;
    double sub_sum = 0.0;
    double current_average = 0.0;
    double percentage = 0.0;
    const char* state_str = "";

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

        status_code = calculate(x_input, base_q0, &q_output);
        if (status_code != 0)
        {
            printf("Ошибка: давление должно быть в диапазоне от 1.0 до 12.0 бар.\n\n");
            continue;
        }

        if (i >= 11 && i <= 37)
        {
            sub_count++;
            sub_sum += q_output;
            current_average = sub_sum / sub_count;
            if (q_output > current_average)
            {
                above_average_count++;
            }
        }

        control_state = check_control(q_output, min_allowed, max_allowed);
        if (control_state == 0)
        {
            state_str = "NORMAL";
        }
        else if (control_state == 1)
        {
            state_str = "LOW (ниже LCL)";
        }
        else
        {
            state_str = "HIGH (выше UCL)";
        }

        printf("Q(%.2f) = %.4f | Статус: %s\n\n", x_input, q_output, state_str);
        i++;
    }

    if (sub_count > 0)
    {
        percentage = ((double)above_average_count / sub_count) * 100.0;
        printf("Анализ Q[11..37] (замеров: %d): среднее = %.4f | Выше среднего: %d (%.2f%%)\n\n",
            sub_count, current_average, above_average_count, percentage);
    }

    return 0;
}

void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int read_pressure(double* x)
{
    if (scanf("%lf", x) != 1)
    {
        clear_stdin();
        return 0;
    }
    clear_stdin();
    return 1;
}

int calculate(double x, double base_q0, double* result_q)
{
    if (x < 1.0 || x > 12.0)
    {
        return -1;
    }

    if (x <= 4.0)
    {
        *result_q = (x - 4.0) / 2.0 + base_q0;
    }
    else if (x <= 8.0)
    {
        *result_q = 4.0 * log(x - 4.0) + 40.0;
    }
    else
    {
        *result_q = 3.0 * sqrt(x - 7.0) + 65.0;
    }

    return 0;
}

int check_control(double q, double lcl, double ucl)
{
    if (q < lcl)
    {
        return 1;
    }
    if (q > ucl)
    {
        return 2;
    }
    return 0;
}
