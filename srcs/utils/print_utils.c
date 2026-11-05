/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:30:28 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/05 18:58:40 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

void	pstr(const char *str, int fd)
{
	if (!str)
		return ;
	while (*str)
		write(fd, str++, 1);
	return ;
}

void	pint(int nbr, int fd)
{
	char	c;

	c = (nbr % 10) + '0';
	if (nbr == -2147483648)
	{
		return (pstr("-2147483648", fd));
	}
	if (nbr < 0)
	{
		pstr("-", fd);
		nbr = -nbr;
	}
	if (nbr > 9)
		pint((nbr / 10), fd);
	write(fd, &c, 1);
}
