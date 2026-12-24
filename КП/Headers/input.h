#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include "process.h"

#define NAME_SIZE 256

/** @brief Пропускает остаток строки стандартного ввода */
void clear_stdin(void);
/** @brief Изменяет настройки по запросу пользователя */
void edit_settings(Settings* settings);
/** @brief Открывает источник данных; имя "-" означает stdin. NULL при ошибке */
FILE* open_input(const char* name);
/** @brief Обрабатывает поток по одной записи до конца.
 *  interactive = 1: ручной ввод, 0 завершает работу. report может быть NULL */
void process_stream(FILE* in, FILE* report, const Settings* settings, int interactive);
/** @brief Запрашивает имена файлов и обрабатывает выбранный источник */
void run_file_mode(const Settings* settings);
/** @brief Закрывает файл; stdin и NULL не трогает */
void close_file(FILE* file);

#endif
