/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_utils1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: comaheux <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 12:43:48 by comaheux          #+#    #+#             */
/*   Updated: 2026/11/13 13:07:27 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"
#include "simple_sort.h"

void	sort_three(t_list **stacka, t_config *config)
{
	t_list	*max;

	max = find_max(*stacka);
	if (max == *stacka)
		ra(stacka, config);
	else if ((*stacka)->next == max)
		rra(stacka, config);
	if ((*stacka)->value > (*stacka)->next->value)
		sa(stacka, config);
}

void	min_on_top(t_list **stacka, t_config *config)
{
	while ((*stacka)->value != find_min(*stacka)->value)
	{
		if (find_min(*stacka)->mediane == 1)
			ra(stacka, config);
		else
			rra(stacka, config);
	}
}

t_list	*find_max(t_list	*stackb)
{
	t_list	*ptr_b;
	t_list	*max_target;
	int		x;

	ptr_b = stackb;
	x = ptr_b->value;
	while (ptr_b)
	{
		if (x <= ptr_b->value)
		{
			x = ptr_b->value;
			max_target = ptr_b;
		}
		ptr_b = ptr_b->next;
	}
	return (max_target);
}

void	find_target_b(t_list	*stacka, t_list	*stackb)
{
	int		x;
	int		y;
	t_list	*target_b;
	t_list	*ptr_a;

	while (stackb)
	{
		ptr_a = stacka;
		for_the_normbis(&x, &y);
		while (ptr_a)
		{
			if ((ptr_a->value > stackb->value) && ptr_a->value <= x)
			{
				x = ptr_a->value;
				y = 1;
				target_b = ptr_a;
			}
			ptr_a = ptr_a->next;
		}
		if (y == 0)
			stackb->target = find_min(stacka);
		else
			stackb->target = target_b;
		stackb = stackb->next;
	}
}

t_list	*find_min(t_list	*stacka)
{
	int		x;
	t_list	*ptr_a;
	t_list	*target_min;

	ptr_a = stacka;
	x = ptr_a->value;
	while (ptr_a)
	{
		if (x >= ptr_a->value)
		{
			x = ptr_a->value;
			target_min = ptr_a;
		}
		ptr_a = ptr_a->next;
	}
	return (target_min);
}
