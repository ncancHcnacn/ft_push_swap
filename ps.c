/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:30:06 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/05 18:55:28 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/ps.h"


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

int	main(int ac, char **av)
{
	t_config	config;
	t_list		*stacka;
	t_list		*tmp;

	flags_getter(ac, av, &config);

	printf("=== AFFICHAGE CONFIG ===\n");
	printf("%s", config.method);
	printf("\nbench = %d", config.bench);
	printf("\nstarting_index = %d", config.starting_index);

	stacka = m_lstcreator(&config, ac, av);

	tmp = stacka;
	printf("\n=== AFFICHAGE STACKA ===");
	while (tmp)
	{
		printf("\n%d", tmp->value);
		tmp = tmp->next;
	}
	return (0);
}
