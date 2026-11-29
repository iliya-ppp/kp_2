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

int main(void)
{
    const double base_q0 = 44.39;
    const double min_allowed = base_q0 * 0.95;
    const double max_allowed = base_q0 * 1.05;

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

    setlocale(LC_ALL, "RUS");

    printf("Программа мониторинга и статистического контроля давления сырья.\n");
    printf("Назначение: расчет показателя качества Q(X) по входному давлению X\n");
    printf("(от 1.0 до 12.0 бар), контроль допусков [%.4f; %.4f] и анализ\n", min_allowed, max_allowed);

    while (i <= N)
    {
        printf("[%d/%d] Введите значение давления X (бар): ", i, N);

        if (!read_pressure(&x_input))
        {
            printf("Ошибка: требуется числовое значение.\n\n");
            continue;
        }

        q_output = 0.0;
        status_code = calculate(x_input, base_q0, &q_output);

        if (status_code == -1)
        {
            printf("Ошибка : давление %.2f бар выходит за рамки(1-12 бар)!\n\n", x_input);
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

        printf("Результат Q(X) = %.4f\n", q_output);

        if (control_state == 0)
        {
            printf("Статус: в норме\n");
        }
        else if (control_state == 1)
        {
            printf("Статус: отклонение(ниже) \n");
        }
        else
        {
            printf("Статус: отклонение (выше)\n");
        }
        printf("\n");

        i++;
    }

    if (sub_count > 0)
    {
        percentage = ((double)above_average_count / sub_count) * 100.0;
    }

    printf("Всего проанализировано шагов (с 11 по 37): %d\n", sub_count);
    printf("Итоговое среднее арифметическое диапазона: %.4f\n", sub_count > 0 ? (sub_sum / sub_count) : 0.0);
    printf("Количество значений выше среднего: %d\n", above_average_count);
    printf("Доля этих значений: %.2f%%\n", percentage);

    return 0;
}

int read_pressure(double* x)
{
    int c;
    if (scanf("%lf", x) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        return 0;
    }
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
    else if (x > 4.0 && x <= 8.0)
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
    else if (q > ucl)
    {
        return 2;
    }
    return 0;
}

