/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:30:06 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 12:05:33 by ncanchel         ###   ########.fr       */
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

int	main(int ac, char **av)
{
	// JE RAMENE MON PRINTF AVEC UN FORMAT POUR FLOAT
	// CHANGER LE SPLIT POUR CELUI DE LIBFT
	// PARSING DANS LE ATOI SUR CHAQUE AV
	// FAIRE FULL FREE SUR LA LISTE EN CAS ERREUR OU FIN PROG
	// FAIRE LE FLOAT DU RETOUR DISORDER DU BENCH
	// FAIRE LE BENCH
	// OPTI LES FONCTIONS
	// CLEAN LES FICHIERS + DIR
	t_config	config;
	t_list		*stacka;
	t_list		*tmp;

	flags_getter(ac, av, &config);

	m_printf(1, "=== AFFICHAGE CONFIG ===\n");
	m_printf(1, "METHOD = %s", config.method);
	m_printf(1, "\nBENCH = %d", config.bench);
	m_printf(1, "\nSTARTING INDEX = %d", config.starting_index);

	stacka = get_data(&config, av);
	if (!stacka)
		return (0);
	m_printf(1, "\nDISORDER = %f\n", compute_disorder(stacka));

	tmp = stacka;
	m_printf(1, "\n=== AFFICHAGE STACKA ===");
	while (tmp)
	{
		m_printf(1, "\nINDEX = %d\n", tmp->index);
		m_printf(1, "VALUE = %d\n", tmp->value);
		m_printf(1, "PRIO = %d\n", tmp->priority);
		m_printf(1, "NEXT = %p\n", tmp->next);
		m_printf(1, "HIM = %p\n", tmp);
		m_printf(1, "PREV = %p\n", tmp->prev);
		m_printf(1, "\n\n");
		tmp = tmp->next;
	}
	tmp = stacka;
	if (!m_lstduplicata_checker(tmp))
	{
		m_printf(1, "Il y a des duplicatas.");
		m_printf(1, "leaks car pas de free.");
		return (0);
	}
	m_printf(1, "Il n'y a pas de duplicatas.");
	tmp = stacka;
	while (stacka)
	{
		tmp = stacka;
		stacka = stacka->next;
		free(tmp);
	}
	free(stacka);
	return (0);
}
