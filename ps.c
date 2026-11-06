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

	printf("=== AFFICHAGE CONFIG ===\n");
	printf("METHOD = %s", config.method);
	printf("\nBENCH = %d", config.bench);
	printf("\nSTARTING INDEX = %d", config.starting_index);

	stacka = get_data(&config, av);
	if (!stacka)
		return (0);
	printf("\nDISORDER = %d\n", compute_disorder(stacka));

	tmp = stacka;
	printf("\n=== AFFICHAGE STACKA ===");
	while (tmp)
	{
		printf("\nINDEX = %d\n", tmp->index);
		printf("VALUE = %d\n", tmp->value);
		printf("PRIO = %d\n", tmp->priority);
		printf("NEXT = %p\n", tmp->next);
		printf("HIM = %p\n", tmp);
		printf("PREV = %p\n", tmp->prev);
		printf("\n\n");
		tmp = tmp->next;
	}

	//FREEEEEEEE
	while (stacka)
	{
		tmp = stacka;
		stacka = stacka->next;
		free(tmp);
	}
	free(stacka);
	return (0);
}
