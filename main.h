#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <unistd.h>

int _printf(const char *format, ...);
int _putchar(char c);
int print_char(va_list args);
int print_string(va_list args);
int print_percent(va_list args);
int print_int(va_list args);
int print_unsigned_number(unsigned int n);
int print_binary(va_list args);
int print_binary_number(unsigned int n);

#endif /* MAIN_H */
