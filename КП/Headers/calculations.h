#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define N 60
#define WINDOW_FIRST 11
#define WINDOW_LAST 37
#define BASE_Q0 44.39
#define LCL (BASE_Q0 * 0.95)
#define UCL (BASE_Q0 * 1.05)

/** @brief Вычисляет Q(X). Возвращает 0 при успехе, -1 при выходе за [1.0; 12.0] */
int calculate(double x, double* result_q);
/** @brief Возвращает статус: NORMAL, LOW или HIGH */
const char* get_state(double q);

#endif
