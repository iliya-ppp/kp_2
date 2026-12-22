#include <math.h>
#include "calculations.h"

int calculate(double x, double* result_q)
{
    /* такая форма условия отсекает и значение nan */
    if (!(x >= 1.0 && x <= 12.0))
    {
        return -1;
    }

    if (x <= 4.0)
    {
        *result_q = (x - 4.0) / 2.0 + BASE_Q0;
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

const char* get_state(double q)
{
    if (q < LCL)
    {
        return "LOW (ниже LCL)";
    }
    if (q > UCL)
    {
        return "HIGH (выше UCL)";
    }
    return "NORMAL";
}

void stats_add(Stats* stats, int index, double q)
{
    if (index >= WINDOW_FIRST && index <= WINDOW_LAST)
    {
        stats->values[stats->count] = q;
        stats->count++;
    }
}

int stats_result(const Stats* stats, double* average, int* above)
{
    double sum = 0.0;
    int i;

    if (stats->count == 0)
    {
        return -1;
    }

    for (i = 0; i < stats->count; i++)
    {
        sum += stats->values[i];
    }
    *average = sum / stats->count;

    *above = 0;
    for (i = 0; i < stats->count; i++)
    {
        if (stats->values[i] > *average)
        {
            (*above)++;
        }
    }

    return 0;
}
