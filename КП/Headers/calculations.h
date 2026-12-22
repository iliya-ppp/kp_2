#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define N 60
#define WINDOW_FIRST 11
#define WINDOW_LAST 37
#define WINDOW_SIZE (WINDOW_LAST - WINDOW_FIRST + 1)

#define BASE_Q0 44.39
#define LCL (BASE_Q0 * 0.95)
#define UCL (BASE_Q0 * 1.05)

/** @brief Значения Q(X), попавшие в окно контроля */
typedef struct {
    double values[WINDOW_SIZE];
    int count;
} Stats;

/** @brief Вычисляет Q(X). Возвращает 0 при успехе, -1 при выходе за [1.0; 12.0] */
int calculate(double x, double* result_q);
/** @brief Возвращает статус: NORMAL, LOW или HIGH */
const char* get_state(double q);
/** @brief Запоминает q, если номер замера попадает в окно 11..37 */
void stats_add(Stats* stats, int index, double q);
/** @brief Считает итоговое среднее окна и число значений выше него.
 *  Возвращает 0 при успехе, -1 если окно пустое */
int stats_result(const Stats* stats, double* average, int* above);

#endif
