/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:30:06 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 00:15:40 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/ps.h"

int main(int ac, char **av)
{
	t_config	config;
	t_list		*stacka;
	t_list		*stackb;

	if (ac == 1)
		return (m_printf(STDERR, "Error\n"), 0);
	flags_getter(ac, av, &config);
	stackb = NULL;
	stacka = get_data(&config, av);
	if (!stacka)
		return (free_stacks(stacka, stackb), m_printf(STDERR, "Error\n"), 0);
	if (!m_lstduplicata_checker(stacka))
		return (free_stacks(stacka, stackb), m_printf(STDERR, "Error\n"), 0);
	method_manager(&stacka, &stackb, &config);
	if (config.bench == TRUE)
		bench_exe(&config);
	free_stacks(stacka, stackb);
	return (0);
}

/*
int	main(int ac, char **av)
{
	t_config	config;
	t_list		*stacka;
	t_list		*stackb;
	t_list		*cur[2];
	t_list		*tmp;
	char		buf[64];
	char		*titles[2] = {"AVANT OPERATION", "APRES OPERATION"};
	int			step;
	int			line;
	int			side;

	flags_getter(ac, av, &config);
	stackb = NULL;
	stacka = get_data(&config, av);
	if (!stacka)
		return (0);
	if (!m_lstduplicata_checker(stacka))
	{
		m_printf(1, "Il y a des duplicatas.\n");
		while (stacka)
		{
			tmp = stacka->next;
			free(stacka);
			stacka = tmp;
		}
		return (0);
	}
	config.disorder = compute_disorder(stacka);
	m_printf(1, "=== AFFICHAGE CONFIG ===\n");
	m_printf(1, "METHOD = %s\n", config.method);
	m_printf(1, "BENCH = %d\n", config.bench);
	m_printf(1, "STARTING INDEX = %d\n", config.starting_index);
	m_printf(1, "DISORDER = %f\n", config.disorder);
	step = 0;
	while (step < 2)
	{
		printf("\n=== %s ===\n", titles[step]);
		printf("%-44s | %s\n", "STACK A", "STACK B");
		printf("-----------------------------------------------------------------------------------------\n");
		cur[0] = stacka;
		cur[1] = stackb;
		while (cur[0] || cur[1])
		{
			line = 0;
			while (line < 3)
			{
				side = 0;
				while (side < 2)
				{
					buf[0] = '\0';
					if (cur[side] && line == 0)
						snprintf(buf, 64, "[%3d] val=%-11d "
							"prio=%-3d rank=%-3d",
							cur[side]->index, cur[side]->value,
							cur[side]->priority,
							cur[side]->rank);
					else if (cur[side] && line == 1)
						snprintf(buf, 64, "  me   %p", (void *)cur[side]);
					else if (cur[side])
						snprintf(buf, 64, "  prev %-14p next %p",
							(void *)cur[side]->prev,
							(void *)cur[side]->next);
					if (side == 0)
						printf("%-44s | ", buf);
					else
						printf("%s\n", buf);
					side++;
				}
				line++;
			}
			printf("\n");
			if (cur[0])
				cur[0] = cur[0]->next;
			if (cur[1])
				cur[1] = cur[1]->next;
		}
		if (step == 0)
		{
			chunk_sort(&stacka, &stackb, &config);
		}
		step++;
	}
	m_printf(STDOUT, "\nDISORDER RESULTAT = %f\n", compute_disorder(stacka));
	if (config.bench == TRUE)
		bench_exe(&config);
	while (stacka)
	{
		tmp = stacka->next;
		free(stacka);
		stacka = tmp;
	}
	while (stackb)
	{
		tmp = stackb->next;
		free(stackb);
		stackb = tmp;
	}
	return (0);
}
*/
