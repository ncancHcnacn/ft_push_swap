/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: comaheux <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 14:10:50 by comaheux          #+#    #+#             */
/*   Updated: 2026/11/13 12:41:18 by comaheux         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"
#include "simple_sort.h"

void	from_a_to_b(t_list **stacka, t_list **stackb, t_config *config)
{
	t_list	*the_one;

	the_one = get_the_one(*stacka);
	if (!the_one)
		return ;
	if (the_one->mediane == 1 && the_one->target->mediane == 1)
	{
		while (*stackb != the_one->target && *stacka != the_one)
			rr(stacka, stackb, config);
		get_position(*stacka);
		get_position(*stackb);
	}
	else if (the_one->mediane == 0 && the_one->target->mediane == 0)
	{
		while (*stackb != the_one->target && *stacka != the_one)
			rrr(stacka, stackb, config);
		get_position(*stacka);
		get_position(*stackb);
	}
	pre_push(stacka, stackb, the_one, config);
	pb(stacka, stackb, config);
}

void	from_b_to_a(t_list **stacka, t_list **stackb, t_config *config)
{
	t_list	*to_push;

	to_push = (*stackb)->target;
	while (*stacka != to_push)
	{
		if (to_push->mediane == 1)
			ra(stacka, config);
		else
			rra(stacka, config);
	}
	pa(stacka, stackb, config);
}

void	pre_push(t_list **a, t_list **b, t_list	*the_one, t_config *config)
{
	while ((*a != the_one) || (*b != the_one->target))
	{
		if ((the_one->mediane == 1) && (*a != the_one))
			ra(a, config);
		else if (*a != the_one)
			rra(a, config);
		if ((the_one->target->mediane == 1) && (*b != the_one->target))
			rb(b, config);
		else if (*b != the_one->target)
			rrb(b, config);
	}
}

t_list	*get_the_one(t_list	*stackx)
{
	if (!stackx)
		return (NULL);
	while (stackx)
	{
		if (stackx->to_push == 1)
			return (stackx);
		stackx = stackx->next;
	}
	return (NULL);
}

void	find_the_one(t_list	*stackx)
{
	int		sales;
	t_list	*the_one;
	t_list	*ptrx;

	if (!stackx)
		return ;
	ptrx = stackx;
	sales = ptrx->cost;
	while (ptrx)
	{
		ptrx->to_push = 0;
		if (ptrx->cost <= sales)
		{
			sales = ptrx->cost;
			the_one = ptrx;
		}
		ptrx = ptrx->next;
	}
	the_one->to_push = 1;
}
