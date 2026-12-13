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
