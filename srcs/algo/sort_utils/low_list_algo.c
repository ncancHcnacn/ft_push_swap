/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   low_list_algo.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:11:02 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/10 19:23:52 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

static void	low_list_sort_two(t_list **stacka, t_config *config)
{
	if (sort_get_size(stacka) == 2)
		sa(stacka, config);
	return ;
}

void	low_list_sort_three(t_list **stacka, t_config *config)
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

void	low_list_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	if (!stacka || !stackb || !*stacka)
		return ;
	low_list_sort_two(stacka, config);
	low_list_sort_three(stacka, config);

	return ;
}
