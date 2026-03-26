/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   printers.h                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: mmelo <mmelo@student.codam.nl>               +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/20 15:56:20 by mmelo         #+#    #+#                 */
/*   Updated: 2026/03/26 15:17:50 by mmelo         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef PRINTERS_H
# define PRINTERS_H
# include <stdint.h>
# include <stddef.h>
# include <unistd.h>

void	putptr_count(void *ptr, int *count);
void	putnbr_count(int n, int *count);
void	putbighexa_count(unsigned int n, int *count);
void	puthexa_count(unsigned int n, int *count);
void	putunsignednbr_count(unsigned int n, int *count);
void	putchar_count(char c, int *count);
void	putstr_count(char *s, int *count);

#endif