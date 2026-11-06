/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:30:06 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 14:36:02 by ncanchel         ###   ########.fr       */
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

void	bench_exe(t_config *config)
{
	if (!config)
		return ;
	config->opp_t = config->sa_t + config->sb_t + config->ss_t + config->pa_t
		+ config->pb_t + config->ra_t + config->rb_t + config->rr_t
		+ config->rra_t + config->rrb_t + config->rrr_t;
	m_printf(STDERR, "[bench] disorder: %f\n", config->disorder);
	if (!m_strcmp(config->method, "--simple"))
		m_printf(STDERR, "[bench] strategy: Simple / O(n^2)\n");
	if (!m_strcmp(config->method, "--medium"))
		m_printf(STDERR, "[bench] strategy: Medium / O(n√n)\n");
	if (!m_strcmp(config->method, "--complex"))
		m_printf(STDERR, "[bench] strategy: Complex / O(n log n)\n");
	//C'EST LA MERDE POUR LE ADAPTATIF
	m_printf(STDERR, "[bench] total_ops: %d\n", config->opp_t);
	m_printf(STDERR, "[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n",
			config->sa_t, config->sb_t, config->ss_t, config->pa_t,
			config->pb_t);
	m_printf(STDERR, "[bench] ra:  %d  rb  %d  rr:  %d  rra:  %d",
			config->ra_t, config->rb_t, config->rr_t, config->rra_t);
	m_printf(STDERR, "  rrb:  %d  rrr:  %d\n", config->rrb_t, config->rrr_t);
	return ;
}

int	main(int ac, char **av)
{
	// CHANGER LE SPLIT POUR CELUI DE LIBFT
	// FAIRE FULL FREE SUR LA LISTE EN CAS ERREUR OU FIN PROG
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
	config.disorder = compute_disorder(stacka);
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
	//SUR ERREUR DE PARSING DANS ATOI / LSTCREATOR / SPLIT - IL FAUDRAIT EXIT AVEC UNE FONCTION FREE
	tmp = stacka;
	if (!m_lstduplicata_checker(tmp))
	{
		m_printf(1, "Il y a des duplicatas.\n");
		m_printf(1, "leaks car pas de free.\n");
		return (0);
	}
	m_printf(1, "Il n'y a pas de duplicatas.\n");
	tmp = stacka;
	if (config.bench == TRUE)
		bench_exe(&config);
	while (stacka)
	{
		tmp = stacka;
		stacka = stacka->next;
		free(tmp);
	}
	free(stacka);
	return (0);
}
