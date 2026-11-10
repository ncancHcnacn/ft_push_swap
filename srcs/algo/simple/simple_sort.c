/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:42:40 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/10 19:59:39 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

static void	ins_clear_stackb(t_list **stacka, t_list **stackb, t_config *config)
{
	int	max;

	if (!*stackb)
		return ;
	max = sort_get_higher(stackb);
	if (sort_get_pos(stackb, max) <= (sort_get_size(stackb) / 2))
		while ((*stackb)->value != max)
			rb(stackb, config);
	else
		while ((*stackb)->value != max)
			rrb(stackb, config);
	while (*stackb)
		pa(stacka, stackb, config);
	return ;
}

static int	ins_val_btwn_mn_mx(t_list **stacka)
{
	int	min;
	int	max;

	min = sort_get_lower(stacka);
	max = sort_get_higher(stacka);
	if (sort_get_pos(stacka, min) <= sort_get_pos(stacka, max))
		return (min);
	else
		return (max);
}

static	void	ins_push_to_b(t_list **a, t_list **b, int val, t_config *cfg)
{
	if (val == sort_get_higher(a))
	{
		pb(a, b, cfg);
		rr(a, b, cfg);
	}
	else
		pb(a, b, cfg);
	return ;
}

void	simple_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	int	value;
	int	size;
	int	pos;

	low_list_sort(stacka, stackb, config);
	if (compute_disorder(*stacka) == 0)
		return ;
	size = sort_get_size(stacka);
	while (*stacka)
	{
		value = ins_val_btwn_mn_mx(stacka);
		pos = sort_get_pos(stacka, value);
		if (pos <= (size / 2))
			while ((*stacka)->value != value)
				ra(stacka, config);
		else
			while ((*stacka)->value != value)
				rra(stacka, config);
		ins_push_to_b(stacka, stackb, value, config);
		size--;
	}
	ins_clear_stackb(stacka, stackb, config);
	return ;
}
