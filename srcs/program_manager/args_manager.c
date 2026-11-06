/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_manager.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 15:03:50 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 15:04:12 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

int	flags_checker(const char *flag)
{
	return ((!m_strcmp(flag, "--simple"))
			|| (!m_strcmp(flag, "--medium"))
			|| (!m_strcmp(flag, "--complex"))
			|| (!m_strcmp(flag, "--adaptative")));
}

void	flags_getter(int ac, char **av, t_config *config)
{
	config->starting_index = 1;
	config->bench = FALSE;
	config->method = "--adaptative";
	while (config->starting_index < ac)
	{
		if (!m_strcmp(av[config->starting_index], "--bench"))
			config->bench = TRUE;
		else if (flags_checker(av[config->starting_index]))
			config->method = av[config->starting_index];
		else
			break;
		config->starting_index += 1;
	}
}

t_list	*get_data(t_config *config, char **av)
{
	t_list	*stacka;

	if (!av[config->starting_index])
		return (NULL);
	if (av[config->starting_index + 1] == NULL)
	{
		stacka = m_lstcreator(m_split(av[config->starting_index], " "));
		if (!stacka)
			return (NULL);
	}
	else
		stacka = m_lstcreator(av + config->starting_index);
	return (stacka);
}
