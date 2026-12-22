#ifndef STATISTICS_H
#define STATISTICS_H

#include "calculations.h"

/** @brief Накопленные значения Q(X); ячейка i соответствует замеру i + 1 */
typedef struct {
    double q[N];
    int valid[N];   /* 1, если замер корректен */
} Dataset;

/** @brief Очищает набор данных */
void data_clear(Dataset* data);
/** @brief Сохраняет значение q замера с номером index (от 1 до N) */
void data_add(Dataset* data, int index, double q);
/** @brief Возвращает число корректных замеров в окне 11..37 */
int stats_count(const Dataset* data);
/** @brief Считает среднее по окну. Возвращает 0 при успехе, -1 если окно пустое */
int stats_average(const Dataset* data, double* average);
/** @brief Возвращает число значений окна строго выше среднего */
int stats_above_average(const Dataset* data);
/** @brief Возвращает долю значений выше среднего в процентах (0 для пустого окна) */
double stats_above_percent(const Dataset* data);

#endif
