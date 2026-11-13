/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: comaheux <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 22:17:58 by comaheux          #+#    #+#             */
/*   Updated: 2026/11/13 13:04:47 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"
#include "simple_sort.h"

void	simple_sort(t_list **stacka, t_list **stackb, t_config	*config)
{
	int	size;

	low_list_sort(stacka, stackb, config);
	if (compute_disorder(*stacka) == 0)
		return ;
	if (!*stackb)
		pb(stacka, stackb, config);
	size = sort_get_size(stacka);
	while (size-- > 3 && compute_disorder(*stacka) != 0)
	{
		set_up(*stacka, *stackb, 1);
		from_a_to_b(stacka, stackb, config);
	}
	if (sort_get_size(stacka) == 3)
		sort_three(stacka, config);
	while (*stackb)
	{
		set_up(*stacka, *stackb, 2);
		from_b_to_a(stacka, stackb, config);
	}
	get_position(*stacka);
	min_on_top(stacka, config);
}

void	set_up(t_list	*stacka, t_list	*stackb, int selector)
{
	get_position(stacka);
	get_position(stackb);
	if (selector == 1)
	{
		find_target_a(stacka, stackb);
		cost_setup(stacka, stackb);
		find_the_one(stacka);
		return ;
	}
	find_target_b(stacka, stackb);
}

void	get_position(t_list	*stack_x)
{
	int	x;
	int	mediane;

	x = 0;
	if (!stack_x)
		return ;
	mediane = (sort_get_size(&stack_x) / 2);
	while (stack_x)
	{
		stack_x->index = x;
		if (x <= mediane)
			stack_x->mediane = 1;
		else
			stack_x->mediane = 0;
		stack_x = stack_x->next;
		x++;
	}
}

void	cost_setup(t_list	*stacka, t_list	*stackb)
{
	int	size_a;
	int	size_b;

	size_a = sort_get_size(&stacka);
	size_b = sort_get_size(&stackb);
	while (stacka)
	{
		stacka->cost = stacka->index;
		if (stacka->mediane == 0)
			stacka->cost = size_a - (stacka->index);
		if (stacka->target->mediane == 1)
			stacka->cost += stacka->target->index;
		else
			stacka->cost += size_b - (stacka->target->index);
		stacka = stacka->next;
	}
}

void	find_target_a(t_list *stacka, t_list	*stackb)
{
	int		x;
	int		y;
	t_list	*el_target;
	t_list	*ptr_b;

	while (stacka)
	{
		ptr_b = stackb;
		for_the_norm(&x, &y);
		while (ptr_b)
		{
			if ((ptr_b->value < stacka->value) && (x <= ptr_b->value))
			{
				x = ptr_b->value;
				y = 1;
				el_target = ptr_b;
			}
			ptr_b = ptr_b->next;
		}
		if (y == 0)
			stacka->target = find_max(stackb);
		else
			stacka->target = el_target;
		stacka = stacka->next;
	}
}
