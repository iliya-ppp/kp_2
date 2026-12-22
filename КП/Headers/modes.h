#ifndef MODES_H
#define MODES_H

/** @brief Пропускает остаток строки во входном потоке */
void clear_stdin(void);
/** @brief Режим ручного ввода */
void run_keyboard_mode(void);
/** @brief Режим чтения из файла */
void run_file_mode(void);

#endif
