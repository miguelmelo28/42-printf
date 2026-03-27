/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   ft_printf.c                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: mmelo <mmelo@student.codam.nl>               +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/20 15:22:37 by mmelo         #+#    #+#                 */
/*   Updated: 2026/03/27 13:00:03 by mmelo         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include "printers.h"

static char	*ft_strchr(const char *s, int c)
{
	c = c % 256;
	while (*s)
	{
		if (*s == c)
			return ((char *)s);
		s++;
	}
	return (0);
}

const char	*print(const char *str, int *count)
{
	int	i;

	i = -1;
	while (str[++i])
	{
		if (str[i] == '%' && str[i + 1] == '\0')
		{
			(*count) = -1;
			break ;			
		}
		if (str[i] == '%' && ft_strchr("cspdiuxX", str[i + 1]))
			return (&str[i + 1]);
		if (str[i] == '%' && str[i + 1] == '%')
			i++;
		write(1, &str[i], 1);
		(*count)++;
	}
	return (0);
}

int	int_print(int i, char c, int *count)
{
	if (c == 'c')
		putchar_count((char)i, count);
	else if (c == 'd' || c == 'i')
		putnbr_count(i, count);
	else if (c == 'u')
		putunsignednbr_count((unsigned int)i, count);
	else if (c == 'x')
		puthexa_count((unsigned int)i, count);
	else if (c == 'X')
		putbighexa_count((unsigned int)i, count);
	else
		return (0);
	return (1);
}

int	ptr_print(void *ptr, char c, int *count)
{
	if (c == 's')
		putstr_count((char *)ptr, count);
	else if (c == 'p')
		putptr_count(ptr, count);
	else
		return (0);
	return (1);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		count;

	count = 0;
	va_start(args, str);
	if (str == 0)
		return (-1);
	str = print(str, &count);
	while (str)
	{
		if (ft_strchr("cdiuxX", *str))
			int_print(va_arg(args, int), *str, &count);
		else if (ft_strchr("sp", *str))
			ptr_print(va_arg(args, void *), *str, &count);
		str = print(str + 1, &count);
	}
	va_end(args);
	return (count);
}
