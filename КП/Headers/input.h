#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include "process.h"

#define NAME_SIZE 256

/** @brief Результат чтения одной записи */
typedef enum { RECORD_OK, RECORD_BAD, RECORD_END } RecordStatus;

/** @brief Пропускает остаток строки стандартного ввода */
void clear_stdin(void);
/** @brief Изменяет настройки по запросу пользователя */
void edit_settings(Settings* settings);
/** @brief Читает одну строку с числом из потока */
RecordStatus read_record(FILE* in, double* x);
/** @brief Обрабатывает записи по одной до конца потока.
 *  interactive = 1: ручной ввод с подсказками, 0 завершает работу */
void process_stream(FILE* in, const Settings* settings, int interactive);
/** @brief Открывает файл, обрабатывает его и закрывает */
void run_file_mode(const Settings* settings);

#endif
