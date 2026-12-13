#include "main.h"

/**
 * handle_specifier - calls the right print function for a specifier
 * @c: the conversion specifier
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int handle_specifier(char c, va_list args)
{
	if (c == 'c')
		return (print_char(args));
	if (c == 's')
		return (print_string(args));
	if (c == '%')
		return (print_percent(args));
	if (c == 'd' || c == 'i')
		return (print_int(args));
	if (c == 'b')
		return (print_binary(args));
	if (c == 'u')
		return (print_unsigned(args));
	if (c == 'o')
		return (print_octal(args));
	if (c == 'x')
		return (print_hex(args));
	if (c == 'X')
		return (print_HEX(args));

	_putchar('%');
	_putchar(c);
	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: character string with zero or more directives
 *
 * Return: the number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			count += handle_specifier(format[i], args);
		}
		else
		{
			_putchar(format[i]);
			count++;
		}
		i++;
	}
	va_end(args);
	return (count);
}
