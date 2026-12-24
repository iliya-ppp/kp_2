#define _CRT_SECURE_NO_WARNINGS   /* разрешает scanf в Visual Studio */
#include <locale.h>
#include <stdio.h>
#include "input.h"

/** @brief Точка входа: меню программы */
int main(void)
{
    Settings settings = { 44.39, 5.0, 0 };
    int choice = -1;
    int result = 0;

    setlocale(LC_ALL, "RUS");       /* русский текст в консоли */
    setlocale(LC_NUMERIC, "C");     /* точка в дробных числах */

    printf("Мониторинг давления сырья\n");
    while (choice != 0)
    {
        printf("\n1. Ввод с клавиатуры\n2. Чтение из файла\n3. Стандартный ввод\n4. Настройки\n0. Выход\nВыбор: ");
        result = scanf("%d", &choice);
        if (result == EOF)
        {
            break;
        }
        clear_stdin();
        if (result != 1)
        {
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            process_stream(stdin, &settings, 1);
            clearerr(stdin);
            break;
        case 2:
            run_file_mode(&settings);
            break;
        case 3:
            printf("По одному значению в строке. Конец: Ctrl+Z и Enter.\n");
            process_stream(stdin, &settings, 0);
            clearerr(stdin);
            break;
        case 4:
            edit_settings(&settings);
            break;
        case 0:
            break;
        default:
            printf("Введите 0, 1, 2, 3 или 4.\n");
        }
    }
    return 0;
}
