/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   tri.c                                              :+:      :+:    :+:   */
/*                                                   +:+ +:+         +:+      */
/*   By: SGanbaat <sganbaat@student.42lehavre.fr>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/06 05:48:16 by SGanbaat         #+#    #+#              */
/*   Updated: 2026/11/06 09:42:36 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tri.h"
#include <limits.h>

int	is_sorted(t_list *list_a)
{
	if (!list_a)
		return (1);
	while (list_a->next)
	{
		if (list_a->value > list_a->next->value)
			return (0);
		list_a = list_a->next;
	}
	return (1);
}

void	sort_two(t_list **list_a)
{
	if (!is_sorted(*list_a))
		sa(list_a);
}

void	sort_three(t_list **list_a)
{
	t_list	*top;

	top = *list_a;
	if (top->value > top->next->value && top->value > top->next->next->value)
	{
		ra(list_a);
		if (!is_sorted(*list_a))
			sa(list_a);
	}
	else if (top->next->value > top->value \
			&& top->next->value > top->next->next->value)
	{
		rra(list_a);
		if (!is_sorted(*list_a))
			sa(list_a);
	}
	else if (!is_sorted(*list_a))
		sa(list_a);
}

void	ps_complex(t_list **list_a, t_list **list_b)
{
	int	list_len;

	list_len = m_lstsize(*list_a);
	if (list_len == 2)
		sort_two(list_a);
	else if (list_len == 2)
		sort_three(list_a);
	else
		sort_complex(list_a, list_b);
}


t_list	*get_max_value_node(t_list *list)
{
	t_list	*max_node;
	long	max_val;

	if (!list)
		return (NULL);
	max_node = list;
	max_val = list->value;
	while (list)
	{
		if (list->value > max_val)
		{
			max_val = list->value;
			max_node = list;
		}
		list = list->next;
	}
	return (max_node);
}

void	get_target(t_list *list_a, t_list *list_b)
{
	t_list	*current_node_b;
	t_list	*target_node;
	long	best_target_value;

	while (list_a)
	{
		best_target_value = LLONG_MIN;
		current_node_b = list_b
		target_node = NULL;
		while (current_node_b)
		{
			if ((current_node_b->value < list_a->value) && \
				(current_node_b->value > best_target_value))
			{
				best_target_value = current_node_b->value;
				target_node = current_node_b;
			}
			current_node_b = current_node_b->next;
		}
		if (!target_node)
			list_a->target = get_max_value_node(list_b);
		else
			list_a-target = target_node;
		list_a = list_a->next;
	}
}

void	get_cost(t_list *list_a, t_list *list_b)
{
	int	len_a;
	int	len_b;

	len_a = m_lstsize(list_a);
	len_b = m_lstsize(list_b);
	while (list_a)
	{
		if (list_a->above_median)
			list_a->push_cost = list_a->index;
		else
			list_a->push_cost = len_a - (list_a->index);
		if (list_a->target_node->above_median)
			list_a->push_cost += list_a->target_node->index;
		else
			list_a->push_cost += len_b - (list_a->target_node->index);
		list_a = list_a->next;
	}
}

t_list	*get_cheapest(t_list *list_a)
{
	t_list	*cheapest_node;
	long	cheapest_cost;

	if (!list_a)
		return (NULL);
	cheapest_node = list_a;
	cheapest_cost = list_a->push_cost;
	while (list_a)
	{
		if (list_a->push_cost < cheapest_cost)
		{
			cheapest_cost = list_a->push_cost;
			cheapest_node = list_a;
		}
		list_a = list_a->next;
	}
	return (cheapest_node);
}

void	rotate_both(t_list **a, t_list **b, t_list *curr, int rev)
{
	while (*a != curr && *b != curr->target_node)
	{
		if (rev)
			rrr(a, b);
		else
			rr(a, b);
	}
}

void	do_cheapest(t_list **list_a, t_list **list_b, t_list *cheapest)
{
	if (cheapest->above_median && cheapest->target_node->above_median)
		rotate_both(list_a, list_b, cheapest, 0);
	else if (!cheapest->above_median && !cheapest->target_node->above_median)
		rotate_both(list_a, list_b, cheapest, 1);
	while (*list_a != cheapest)
	{
		if (cheapest->above_median)
			ra(list_a);
		else
			rra(list_a);
	}
	while (*list_b != cheapest->target_node)
	{
		if (cheapest->target_node->above_median)
			rb(list_b);
		else
			rrb(list_b);
	}
	pb(list_a, list_b);
}

void	sort_complex(t_list **list_a, t_list **list_b)
{
	int	list_len;

	list_len = m_lstsize(*list_a);
	pb(list_a, list_b);
	pb(list_a, list_b);
	list_len -= 2;
	while (list_len > 3)
	{
		init_nodes_a(*list_a, *list_b);
		do_cheapest(list_a, list_b, get_cheapest(*list_a));
		list_len--;
	}
	sort_three(list_a);
	while (*list_b)
	{
		
	}
}