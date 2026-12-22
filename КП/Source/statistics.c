#include "statistics.h"

/** @brief Проверяет, есть ли в ячейке i корректное значение из окна */
static int in_window(const Dataset* data, int i)
{
    return data->valid[i] && i + 1 >= WINDOW_FIRST && i + 1 <= WINDOW_LAST;
}

void data_clear(Dataset* data)
{
    int i;
    for (i = 0; i < N; i++)
    {
        data->q[i] = 0.0;
        data->valid[i] = 0;
    }
}

void data_add(Dataset* data, int index, double q)
{
    if (index >= 1 && index <= N)
    {
        data->q[index - 1] = q;
        data->valid[index - 1] = 1;
    }
}

int stats_count(const Dataset* data)
{
    int i;
    int count = 0;
    for (i = 0; i < N; i++)
    {
        if (in_window(data, i))
        {
            count++;
        }
    }
    return count;
}

int stats_average(const Dataset* data, double* average)
{
    int i;
    int count = stats_count(data);
    double sum = 0.0;

    if (count == 0)
    {
        return -1;
    }
    for (i = 0; i < N; i++)
    {
        if (in_window(data, i))
        {
            sum += data->q[i];
        }
    }
    *average = sum / count;
    return 0;
}

int stats_above_average(const Dataset* data)
{
    int i;
    int above = 0;
    double average = 0.0;

    if (stats_average(data, &average) != 0)
    {
        return 0;
    }
    for (i = 0; i < N; i++)
    {
        if (in_window(data, i) && data->q[i] > average)
        {
            above++;
        }
    }
    return above;
}

double stats_above_percent(const Dataset* data)
{
    int count = stats_count(data);
    if (count == 0)
    {
        return 0.0;
    }
    return 100.0 * stats_above_average(data) / count;
}
