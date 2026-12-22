#include <math.h>
#include "calculations.h"

/** @brief Вычисляет Q(X) по кусочно-заданной функции */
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

/** @brief Определяет статус значения по границам LCL и UCL */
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
