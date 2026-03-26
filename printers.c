/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   printers.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: mmelo <mmelo@student.codam.nl>               +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/23 14:46:17 by mmelo         #+#    #+#                 */
/*   Updated: 2026/03/26 14:53:15 by mmelo         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "printers.h"

void	putchar_count(char c, int *count)
{
	write(1, &c, 1);
	(*count)++;
}

void	putstr_count(char *s, int *count)
{
	if (!s)
	{
		write(1, "(null)", 6);
		(*count) = (*count) + 6;
		return ;
	}
	while (*s)
	{
		write(1, s++, 1);
		(*count)++;
	}
}

void	putnbr_count(int n, int *count)
{
	char	last_digit;
	int		division;
	long	n_;

	n_ = n;
	if (n_ < 0)
	{
		write(1, "-", 1);
		(*count)++;
		n_ = -n_;
	}
	division = n_ / 10;
	last_digit = n_ % 10 + '0';
	if (n_ >= 10)
	{
		putnbr_count(division, count);
	}
	write(1, &last_digit, 1);
	(*count)++;
}

void	putunsignednbr_count(unsigned int n, int *count)
{
	char			last_digit;
	unsigned int	division;

	division = n / 10;
	last_digit = n % 10 + '0';
	if (n >= 10)
	{
		putunsignednbr_count(division, count);
	}
	write(1, &last_digit, 1);
	(*count)++;
}
