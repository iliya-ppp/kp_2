#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <math.h>

#define N 60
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
    const double base_q0 = 44.39;
    const double min_allowed = base_q0 * 0.95;
    const double max_allowed = base_q0 * 1.05;

    int choice = -1;

    setlocale(LC_ALL, "RUS");

    printf("Программа мониторинга и статистического контроля давления сырья.\n");
    printf("Назначение: расчет показателя качества Q(X) по входному давлению X\n");
    printf("(от 1.0 до 12.0 бар), контроль допусков [%.4f; %.4f] и анализ.\n\n", min_allowed, max_allowed);

    do
    {
        print_menu();
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Ошибка: введите номер пункта меню (0, 1 или 2).\n\n");
            continue;
        }
        while (getchar() != '\n');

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

    printf("Введите имя файла с данными (например, data.txt): ");
    if (scanf("%255s", input_filename) != 1)
    {
        while (getchar() != '\n');
        printf("Ошибка чтения имени файла.\n\n");
        return 1;
    }
    while (getchar() != '\n');

    FILE* in_file = fopen(input_filename, "r");
    if (in_file == NULL)
    {
        printf("Не удалось открыть файл\n\n");
        return 1;
    }

    printf("Сохранить результаты в файл result.txt? (1 - да, 0 - нет): ");
    if (scanf("%d", &save_report) != 1)
    {
        save_report = 0;
    }
    while (getchar() != '\n');

    FILE* out_file = NULL;
    if (save_report == 1)
    {
        out_file = fopen("result.txt", "w");
        if (out_file == NULL)
        {
            printf("Не удалось открыть файл для записи\n");
            fclose(in_file);
            return 1;
        }
    }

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

    printf("\n--- Чтение данных из файла '%s' ---\n", input_filename);

    while (i <= N && fscanf(in_file, "%lf", &x_input) == 1)
    {
        status_code = calculate(x_input, base_q0, &q_output);
        if (status_code != 0)
        {
            printf("[%d] X = %.2f -> Ошибка: выход за диапазон [1.0; 12.0]\n", i, x_input);
            if (out_file != NULL && fprintf(out_file, "[%d] X = %.2f -> Ошибка диапазона\n", i, x_input) < 0)
            {
                printf("Ошибка записи в файл\n");
            }
        }
        else
        {
            sub_count++;
            sub_sum += q_output;
            current_average = sub_sum / sub_count;
            if (q_output > current_average)
            {
                above_average_count++;
            }

            control_state = check_control(q_output, min_allowed, max_allowed);
            const char* state_str = (control_state == 0) ? "NORMAL" : (control_state == 1 ? "LOW" : "HIGH");

            printf("[%d] X = %.2f | Q(X) = %.4f | Статус: %s\n", i, x_input, q_output, state_str);
            if (out_file != NULL && fprintf(out_file, "[%d] X = %.2f | Q(X) = %.4f | Статус: %s\n", i, x_input, q_output, state_str) < 0)
            {
                printf("Ошибка записи в файл\n");
            }
        }
        i++;
    }

    if (i == 1)
    {
        printf("В файле нет корректных чисел.\n");
    }
    else if (sub_count > 0)
    {
        percentage = ((double)above_average_count / sub_count) * 100.0;
        printf("\nКраткая сводка: обработано %d корректных замеров, среднее Q(X) = %.4f, выше среднего: %.2f%%\n",
            sub_count, current_average, percentage);
    }

    if (fclose(in_file) == EOF)
    {
        printf("Ошибка закрытия файла\n");
        if (out_file != NULL) fclose(out_file);
        return 1;
    }

    if (out_file != NULL)
    {
        if (fclose(out_file) == EOF)
        {
            printf("Ошибка при закрытии файла result.txt\n");
            return 1;
        }
        printf("Результаты сохранены в result.txt\n");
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

    printf("\n--- Ручной ввод данных (максимум %d замеров) ---\n", N);
    while (i <= N)
    {
        printf("[%d/%d] Введите значение давления X (бар): ", i, N);

        if (!read_pressure(&x_input))
        {
            printf("Ошибка: требуется числовое значение.\n\n");
            continue;
        }

        status_code = calculate(x_input, base_q0, &q_output);
        if (status_code != 0)
        {
            printf("Ошибка: давление должно быть в диапазоне от 1.0 до 12.0 бар.\n\n");
            continue;
        }

        sub_count++;
        sub_sum += q_output;
        current_average = sub_sum / sub_count;
        if (q_output > current_average)
        {
            above_average_count++;
        }

        control_state = check_control(q_output, min_allowed, max_allowed);
        const char* state_str = (control_state == 0) ? "NORMAL" : (control_state == 1 ? "LOW" : "HIGH");

        printf("Q(%.2f) = %.4f | Статус: %s\n\n", x_input, q_output, state_str);
        i++;
    }

    if (sub_count > 0)
    {
        percentage = ((double)above_average_count / sub_count) * 100.0;
        printf("Среднее Q(X) = %.4f | Выше среднего: %.2f%%\n\n", current_average, percentage);
    }

    return 0;
}

int read_pressure(double* x)
{
    if (scanf("%lf", x) != 1)
    {
        while (getchar() != '\n');
        return 0;
    }
    while (getchar() != '\n');
    return 1;
}

int calculate(double x, double base_q0, double* result_q)
{
    if (x < 1.0 || x > 12.0)
    {
        return -1;
    }
    *result_q = base_q0 + (x - 6.5) * 0.5;
    return 0;
}

int check_control(double q, double lcl, double ucl)
{
    if (q < lcl) return 1;
    if (q > ucl) return 2;
    return 0;
}