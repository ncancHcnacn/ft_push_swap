/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basic_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 16:54:46 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/04 20:08:54 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ps.h"
#include <stdio.h>

int	m_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	if (!s1 || !s2)
		return (0);
	while (s1[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

int	flag_checker(const char *av)
{
	if (!av)
		return (0);
	else if (!m_strcmp(av, "--simple"))
		return (1);
	else if (!m_strcmp(av, "--medium"))
		return (1);
	else if (!m_strcmp(av, "--complex"))
		return (1);
	else if (!m_strcmp(av, "--adaptative"))
		return (1);
	else
		return (0);
}
