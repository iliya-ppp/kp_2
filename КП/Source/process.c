#include <math.h>
#include "process.h"

int calculate(double x, double* q)
{
    if (!(x >= X_MIN && x <= X_MAX))
    {
        return -1;
    }

    if (x < 4.0)
    {
        *q = (x - 4.0) / 2.0 + 20.0;
    }
    else if (x == 4.0)
    {
        *q = Q_AT_4;    /* ln(0) не определён */
    }
    else if (x <= 8.0)
    {
        *q = 4.0 * log(x - 4.0) + 40.0;
    }
    else
    {
        *q = 3.0 * sqrt(x - 7.0) + 65.0;
    }
    return 0;
}

ProcessState get_state(double q, const Settings* settings)
{
    double delta = settings->q0 * settings->tolerance / 100.0;

    if (q < settings->q0 - delta)
    {
        return STATE_LOW;
    }
    if (q > settings->q0 + delta)
    {
        return STATE_HIGH;
    }
    return STATE_NORMAL;
}

const char* state_to_string(ProcessState state)
{
    switch (state)
    {
    case STATE_LOW:
        return "LOW";
    case STATE_HIGH:
        return "HIGH";
    default:
        return "NORMAL";
    }
}
