#ifndef MODES_H
#define MODES_H

#include <stdio.h>
#include "statistics.h"

/** @brief Пропускает остаток строки во входном потоке */
void clear_stdin(void);
/** @brief Выводит статистику по накопленным данным в поток out */
void print_statistics(FILE* out, const Dataset* data);
/** @brief Режим ручного ввода, заполняет набор data */
void run_keyboard_mode(Dataset* data);
/** @brief Режим чтения из файла, заполняет набор data */
void run_file_mode(Dataset* data);

#endif
