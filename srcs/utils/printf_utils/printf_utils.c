/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 11:20:31 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 10:18:22 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

int	m_putstr(const char *str, int fd)
{
	int	i;

	if (!str)
		return (m_putstr("(null)", fd));
	i = 0;
	while (*str)
	{
		write(fd, str++, 1);
		i++;
	}
	return (i);
}

int	m_putnbr(long long x, int fd)
{
	int			i;

	i = 0;
	if (x < 0)
	{
		i += m_putchar('-', fd);
		x = -x;
	}
	if (x >= 10)
		i += m_putnbr((x / 10), fd);
	i += m_putchar(((x % 10) + '0'), fd);
	return (i);
}

int	m_putunnbr(unsigned int x, int fd)
{
	int	i;

	i = 0;
	if (x >= 10)
		i += m_putunnbr((x / 10), fd);
	i += m_putchar(((x % 10) + '0'), fd);
	return (i);
}

int	m_puthexa(const char format, unsigned long x, int fd)
{
	char		*hexa_base;
	int			i;

	i = 0;
	if (format == 'x')
	{
		hexa_base = "0123456789abcdef";
		if (x >= 16)
			i += m_puthexa(format, (x / 16), fd);
		i += m_putchar(hexa_base[x % 16], fd);
		return (i);
	}
	if (format == 'X')
	{
		hexa_base = "0123456789ABCDEF";
		if (x >= 16)
			i += m_puthexa(format, x / 16, fd);
		i += m_putchar(hexa_base[x % 16], fd);
		return (i);
	}
	return (0);
}

int	m_putadr(void *adr, int fd)
{
	int		i;

	i = 0;
	if (!adr)
		return (m_putstr("(nil)", fd));
	i += m_putstr("0x", fd);
	i += m_puthexa('x', (unsigned long)adr, fd);
	return (i);
}
