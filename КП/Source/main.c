#define _CRT_SECURE_NO_WARNINGS   /* разрешает scanf в Visual Studio */
#include <locale.h>
#include <stdio.h>
#include "input.h"

/** @brief Точка входа. Необязательный аргумент: имя файла или "-" */
int main(int argc, char* argv[])
{
    Settings settings = { 44.39, 5.0, 0 };
    int choice = -1;
    int result = 0;
    FILE* in = NULL;

    setlocale(LC_ALL, "RUS");       /* русский текст в консоли */
    setlocale(LC_NUMERIC, "C");     /* точка в дробных числах */

    if (argc > 1)
    {
        in = open_input(argv[1]);
        if (in == NULL)
        {
            printf("Ошибка: не удалось открыть файл '%s'.\n", argv[1]);
            return 1;
        }
        process_stream(in, NULL, &settings, 0);
        close_file(in);
        return 0;
    }

    printf("Мониторинг давления сырья\n");
    while (choice != 0)
    {
        printf("\n1. Ввод с клавиатуры\n2. Чтение из файла\n3. Настройки\n0. Выход\nВыбор: ");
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
            process_stream(stdin, NULL, &settings, 1);
            break;
        case 2:
            run_file_mode(&settings);
            break;
        case 3:
            edit_settings(&settings);
            break;
        case 0:
            break;
        default:
            printf("Введите 0, 1, 2 или 3.\n");
        }
    }
    return 0;
}
