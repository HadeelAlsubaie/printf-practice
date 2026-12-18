You are acting as a code reviewer for a C implementation
of printf written for a school project. Your role is
only to review. Do not rewrite the code, do not optimize
it, and do not provide corrected versions. Describe each
issue, explain your reasoning, and point to the file and
function involved.

Project constraints:
- Compiled with gcc -Wall -Werror -Wextra -pedantic -std=gnu89
- Betty coding style: max 40 lines per function, max 5
  functions per file, no global variables
- Allowed functions: write, malloc, free, va_start,
  va_end, va_copy, va_arg
- Must handle: %c %s %% %d %i %b %u %o %x %X
- Not required: field width, precision, length
  modifiers, flags, buffering

Please review the code on:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

Please pay special attention to the Error Handling &
Edge Cases focus area. Do not assume that an issue
exists without evidence from the actual code. If a case
is handled correctly, explain why it is correct. If
information is missing, clearly state what cannot be
verified.

For each point, say how confident you are (high,
medium, low).

Here is the full codebase:
==> main.h <==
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
int print_base(unsigned int n, unsigned int base, int upper);
int print_unsigned(va_list args);
int print_octal(va_list args);
int print_hex(va_list args);
int print_HEX(va_list args);

#endif /* MAIN_H */

==> _printf.c <==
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

==> _putchar.c <==
#include "main.h"

/**
 * _putchar - writes the character c to stdout
 * @c: the character to print
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

==> print_binary.c <==
#include "main.h"

/**
 * print_binary_number - prints an unsigned number in binary recursively
 * @n: the number to print
 *
 * Return: number of digits printed
 */
int print_binary_number(unsigned int n)
{
	int count = 0;

	if (n / 2)
		count += print_binary_number(n / 2);
	_putchar((n % 2) + '0');
	return (count + 1);
}

/**
 * print_binary - prints an unsigned int argument in binary
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_binary(va_list args)
{
	unsigned int n = va_arg(args, unsigned int);

	return (print_binary_number(n));
}

==> print_functions.c <==
#include "main.h"

/**
 * print_char - prints a character
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_char(va_list args)
{
	char c = (char)va_arg(args, int);

	return (_putchar(c));
}

/**
 * print_string - prints a string
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_string(va_list args)
{
	char *s = va_arg(args, char *);
	int count = 0;

	if (s == NULL)
		s = "(null)";

	while (s[count] != '\0')
	{
		_putchar(s[count]);
		count++;
	}
	return (count);
}

/**
 * print_percent - prints a percent sign
 * @args: list of arguments (unused)
 *
 * Return: number of characters printed
 */
int print_percent(va_list args)
{
	(void)args;
	return (_putchar('%'));
}

==> print_numbers.c <==
#include "main.h"

/**
 * print_unsigned_number - prints an unsigned number recursively
 * @n: the number to print
 *
 * Return: number of digits printed
 */
int print_unsigned_number(unsigned int n)
{
	int count = 0;

	if (n / 10)
		count += print_unsigned_number(n / 10);
	_putchar((n % 10) + '0');
	return (count + 1);
}

/**
 * print_int - prints an integer
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_int(va_list args)
{
	int n = va_arg(args, int);
	unsigned int num;
	int count = 0;

	if (n < 0)
	{
		_putchar('-');
		count++;
		num = (unsigned int)(-(n + 1)) + 1;
	}
	else
	{
		num = (unsigned int)n;
	}
	count += print_unsigned_number(num);
	return (count);
}

==> print_unsigned.c <==
#include "main.h"

/**
 * print_base - prints an unsigned number in a given base recursively
 * @n: the number to print
 * @base: the base (8, 10 or 16)
 * @upper: 1 to use uppercase letters for hex digits, 0 for lowercase
 *
 * Return: number of digits printed
 */
int print_base(unsigned int n, unsigned int base, int upper)
{
	char *digits;
	int count = 0;

	if (upper)
		digits = "0123456789ABCDEF";
	else
		digits = "0123456789abcdef";

	if (n / base)
		count += print_base(n / base, base, upper);
	_putchar(digits[n % base]);
	return (count + 1);
}

/**
 * print_unsigned - prints an unsigned int in decimal
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_unsigned(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 10, 0));
}

/**
 * print_octal - prints an unsigned int in octal
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_octal(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 8, 0));
}

/**
 * print_hex - prints an unsigned int in lowercase hexadecimal
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_hex(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 16, 0));
}

/**
 * print_HEX - prints an unsigned int in uppercase hexadecimal
 * @args: list of arguments
 *
 * Return: number of characters printed
 */
int print_HEX(va_list args)
{
	return (print_base(va_arg(args, unsigned int), 16, 1));
}
