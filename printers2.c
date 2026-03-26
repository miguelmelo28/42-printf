/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   printers2.c                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: mmelo <mmelo@student.codam.nl>               +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/23 12:43:52 by mmelo         #+#    #+#                 */
/*   Updated: 2026/03/26 14:53:31 by mmelo         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "printers.h"

static void	putaddress_count(uintptr_t n, int *count)
{
	static char	base[] = "0123456789abcdef";
	char		last_digit;
	uintptr_t	division;

	division = n / 16;
	last_digit = base[n % 16];
	if (n >= 16)
		putaddress_count(division, count);
	write(1, &last_digit, 1);
	(*count)++;
}

void	putptr_count(void *ptr, int *count)
{
	if (ptr == 0)
	{
		write(1, "(nil)", 5);
		(*count) = (*count) + 5;
		return ;
	}
	write(1, "0x", 2);
	(*count)++;
	(*count)++;
	putaddress_count((uintptr_t)ptr, count);
}

void	puthexa_count(unsigned int n, int *count)
{
	static char		base[] = "0123456789abcdef";
	char			last_digit;
	unsigned int	division;

	division = n / 16;
	last_digit = base[n % 16];
	if (n >= 16)
		puthexa_count(division, count);
	write(1, &last_digit, 1);
	(*count)++;
}

void	putbighexa_count(unsigned int n, int *count)
{
	static char		base[] = "0123456789ABCDEF";
	char			last_digit;
	unsigned int	division;

	division = n / 16;
	last_digit = base[n % 16];
	if (n >= 16)
		putbighexa_count(division, count);
	write(1, &last_digit, 1);
	(*count)++;
}
