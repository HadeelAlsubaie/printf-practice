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
