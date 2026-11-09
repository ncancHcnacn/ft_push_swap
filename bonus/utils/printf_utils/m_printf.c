/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_printf.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:55:09 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 19:26:56 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/checker.h"
#include "m_printf.h"

int	m_putchar(const char c, int fd)
{
	write(fd, &c, 1);
	return (1);
}

int	m_putfloat(int x, int fd)
{
	int	i;
	int	xdiv;

	i = 0;
	xdiv = x / 100;
	if (xdiv >= 100)
		i += m_putchar('1', fd);
	if (xdiv >= 10)
		i += m_putchar((xdiv / 10) % 10 + '0', fd);
	i += m_putchar((xdiv % 10) + '0', fd);
	i += m_putchar('.', fd);
	i += m_putchar((x / 10) % 10 + '0', fd);
	i += m_putchar((x % 10) + '0', fd);
	i += m_putchar('%', fd);
	return (i);
}

static	int	format_exe(int fd, va_list args, const char c)
{
	if (c == 'c')
		return (m_putchar(va_arg(args, int), fd));
	if (c == 's')
		return (m_putstr(va_arg(args, char *), fd));
	if (c == '%')
		return (m_putchar('%', fd));
	if (c == 'd' || c == 'i')
		return (m_putnbr(va_arg(args, int), fd));
	if (c == 'u')
		return (m_putunnbr(va_arg(args, unsigned int), fd));
	if (c == 'x' || c == 'X')
		return (m_puthexa(c, va_arg(args, unsigned int), fd));
	if (c == 'p')
		return (m_putadr(va_arg(args, void *), fd));
	if (c == 'f')
		return (m_putfloat(va_arg(args, int), fd));
	return (0);
}

int	m_printf(int fd, const char *format, ...)
{
	va_list	args;
	int		len;

	len = 0;
	va_start(args, format);
	while (*format != '\0')
	{
		if (*format == '%' && *(format + 1))
		{
			len += format_exe(fd, args, *(format + 1));
			format += 2;
		}
		else
			len += m_putchar(*(format++), fd);
	}
	va_end(args);
	return (len);
}
