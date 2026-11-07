/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:30:06 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/07 17:23:46 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/ps.h"

int	main(int ac, char **av)
{
	// CHANGER LE SPLIT POUR CELUI DE LIBFT
	// FAIRE FULL FREE SUR LA LISTE EN CAS ERREUR OU FIN PROG
	// OPTI LES FONCTIONS
	// CLEAN LES FICHIERS + DIR
	t_config	config;
	t_list		*stacka;
	t_list		*stackb;
	t_list		*tmp;

	config_init(&config);
	flags_getter(ac, av, &config);

	m_printf(1, "=== AFFICHAGE CONFIG ===\n");
	m_printf(1, "METHOD = %s", config.method);
	m_printf(1, "\nBENCH = %d", config.bench);
	m_printf(1, "\nSTARTING INDEX = %d", config.starting_index);
	stackb = NULL;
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
	tmp = stacka;
	rra(stacka, &config);
	m_printf(1, "\n=== AFFICHAGE STACKA APRES OPERATION===");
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
