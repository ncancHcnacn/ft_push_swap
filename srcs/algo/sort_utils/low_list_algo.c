/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   low_list_algo.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:11:02 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/10 20:39:28 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

int	chunk_size_getter(t_list **stack)
{
	if (sort_get_size(stack) >= 300)
		return (45);
	else
		return (m_sqrt(sort_get_size(stack)));
}

static void	low_list_sort_two(t_list **stacka, t_config *config)
{
	if (sort_get_size(stacka) == 2)
		sa(stacka, config);
	return ;
}

static void	low_list_sort_three(t_list **stacka, t_config *config)
{
	int	min;
	int	max;

	min = sort_get_pos(stacka, sort_get_lower(stacka)) + 1;
	max = sort_get_pos(stacka, sort_get_higher(stacka)) + 1;
	if (sort_get_size(stacka) == 3)
	{
		if (min == 1 && max == 2)
		{
			rra(stacka, config);
			sa(stacka, config);
		}
		if (min == 2 && max == 3)
			sa(stacka, config);
		if (min == 2 && max == 1)
			ra(stacka, config);
		if (min == 3 && max == 2)
			rra(stacka, config);
		if (min == 3 && max == 1)
		{
			sa(stacka, config);
			rra(stacka, config);
		}
	}
	return ;
}

static void	low_list_sort_five(t_list **stacka, t_list **stackb, t_config *cfg)
{
	int	pos;
	int	min;

	while (sort_get_size(stacka) != 3)
	{
		min = sort_get_lower(stacka);
		pos = sort_get_pos(stacka, min);
		while ((*stacka)->value != min)
		{
			if (pos <= (sort_get_size(stacka) / 2))
				ra(stacka, cfg);
			else
				rra(stacka, cfg);
		}
		pb(stacka, stackb, cfg);
	}
	low_list_sort_three(stacka, cfg);
	pa(stacka, stackb, cfg);
	pa(stacka, stackb, cfg);
	return ;
}

void	low_list_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	if (!stacka || !stackb || !*stacka)
		return ;
	if (sort_get_size(stacka) > 5)
		return ;
	if (sort_get_size(stacka) == 2)
		low_list_sort_two(stacka, config);
	if (sort_get_size(stacka) == 3)
		low_list_sort_three(stacka, config);
	if (sort_get_size(stacka) == 5)
		low_list_sort_five(stacka, stackb, config);
	return ;
}
