#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include "calculations.h"
#include "modes.h"

/** @brief Выводит главное меню */
static void print_menu(void);

/** @brief Точка входа: цикл главного меню */
int main(void)
{
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");

    int choice = -1;
    Dataset data;

    data_clear(&data);


    printf("=================================================================\n");
    printf("Программа мониторинга и статистического контроля давления сырья.\n");
    printf("Вариант 26: расчет Q(X) при X в [1.0; 12.0] бар, контроль\n");
    printf("допусков [%.4f; %.4f] и анализ подвыборки Q[11..37].\n", LCL, UCL);
    printf("=================================================================\n\n");

    do
    {
        print_menu();
        if (scanf("%d", &choice) != 1)
        {
            clear_stdin();
            printf("Ошибка: введите номер пункта меню (0, 1, 2 или 3).\n\n");
            choice = -1;
            continue;
        }
        clear_stdin();

        switch (choice)
        {
        case 1:
            run_keyboard_mode(&data);
            break;
        case 2:
            run_file_mode(&data);
            break;
        case 3:
            print_statistics(stdout, &data);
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

/** @brief Печатает пункты меню */
static void print_menu(void)
{
    printf("=== МЕНЮ ИНТЕРФЕЙСА ===\n");
    printf("1. Ввод значений давления с клавиатуры\n");
    printf("2. Чтение значений давления из файла\n");
    printf("3. Статистика по накопленным данным\n");
    printf("0. Выход\n");
    printf("Выберите режим работы: ");
}
