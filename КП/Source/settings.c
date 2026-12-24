#define _CRT_SECURE_NO_WARNINGS   /* разрешает scanf в Visual Studio */
#include <stdio.h>
#include "input.h"

void clear_stdin(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void edit_settings(Settings* settings)
{
    double q0 = 0.0;
    double tolerance = 0.0;
    int only_alarms = 0;

    printf("\nСейчас: Q0 = %.2f, допуск = %.2f%%, только отклонения = %d\n",
        settings->q0, settings->tolerance, settings->only_alarms);

    printf("Новое Q0 (больше 0): ");
    if (scanf("%lf", &q0) == 1 && q0 > 0.0)
    {
        settings->q0 = q0;
    }
    else
    {
        printf("Значение не изменено.\n");
    }
    clear_stdin();

    printf("Новый допуск, %% (от 0 до 100): ");
    if (scanf("%lf", &tolerance) == 1 && tolerance >= 0.0 && tolerance <= 100.0)
    {
        settings->tolerance = tolerance;
    }
    else
    {
        printf("Значение не изменено.\n");
    }
    clear_stdin();

    printf("Выводить только отклонения (1 - да, 0 - нет): ");
    if (scanf("%d", &only_alarms) == 1 && (only_alarms == 0 || only_alarms == 1))
    {
        settings->only_alarms = only_alarms;
    }
    else
    {
        printf("Значение не изменено.\n");
    }
    clear_stdin();
}
