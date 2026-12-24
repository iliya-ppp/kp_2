#ifndef PROCESS_H
#define PROCESS_H

#define X_MIN 1.0
#define X_MAX 12.0
#define Q_AT_4 44.39   /* значение Q(4) по контрольному примеру */

/** @brief Состояние технологического процесса */
typedef enum { STATE_NORMAL, STATE_LOW, STATE_HIGH } ProcessState;

/** @brief Настройки контроля и вывода */
typedef struct {
    double q0;            /* базовое значение Q0 */
    double tolerance;     /* допуск в процентах от Q0 */
    int only_alarms;      /* 1 - выводить только LOW и HIGH */
} Settings;

/** @brief Вычисляет Q(X). Возвращает 0 при успехе, -1 при выходе за диапазон */
int calculate(double x, double* q);
/** @brief Определяет состояние по Q и настройкам */
ProcessState get_state(double q, const Settings* settings);
/** @brief Возвращает название состояния */
const char* state_to_string(ProcessState state);

#endif
