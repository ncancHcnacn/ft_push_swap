/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:42:40 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/08 00:49:13 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"


void	insertion_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	int	min;
	int	size;
	int	pos;

	if (!*stacka)
		return ;
	size = sort_get_size(stacka);
	while (*stacka)
	{
		min = sort_get_lower(stacka);
		pos = sort_get_pos(stacka, min);
		if (pos <= (size / 2))
			while ((*stacka)->value != min)
				ra(stacka, config);
		else
			while ((*stacka)->value != min)
				rra(stacka, config);
		pb(stacka, stackb, config);
		size--;
	}
	while (*stackb)
		pa(stacka, stackb, config);
	return ;
}
