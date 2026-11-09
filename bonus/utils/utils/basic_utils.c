/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basic_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 18:45:54 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 19:30:02 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/checker.h"

void	m_free_split(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}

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

static void	int_overflow(long result, int sign)
{
	if (result > 2147483647 && sign == 1)
	{
		m_printf(STDERR, "Error\n");
		exit(1);
	}
	if (result > 2147483648 && sign == -1)
	{
		m_printf(STDERR, "Error\n");
		exit(1);
	}
	return ;
}

long	m_atoi(const char *str)
{
	long	result;
	int		sign;
	int		i;

	i = 0;
	result = 0;
	sign = 1;
	while ((str[i] >= 9 && str[i] <= 13) && str[i] == 32)
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = (result * 10) + (str[i] - '0');
		int_overflow(result, sign);
		i++;
	}
	return (result * sign);
}

int	m_is_digit(const char *content)
{
	int	i;

	i = 0;
	if (!content || !content[0])
		return (0);
	if (content[i] == '-' || content[i] == '+')
		i++;
	if (!content[i])
		return (0);
	while (content[i])
	{
		if (content[i] < '0' || content[i] > '9')
			return (0);
		i++;
	}
	return (1);
}
