/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   tri.c                                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: SGanbaat <sganbaat@student.42lehavre.fr>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/06 05:48:16 by SGanbaat         #+#    #+#              */
/*   Updated: 2026/11/06 06:24:56 by SGanbaat        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "tri.h"

int	is_sorted(t_list *list_a)
{
	t_list	*current;

	current = list_a
	while (current->next)
	{
		if (current->value > current->next->value)
			return (0);
		current = current->next;
	}
	return (1);
}

void	sort_two(t_list **list_a)
{
	if (!is_sorted)
		sa(list_a);
}

void	sort_three(t_list **list_a)
{
	t_list	*current;

	if (!is_sorted)
		current = list_a[0];
	{
		if ((current->value > current->next->value) && \
				(current->value > current->next->next->value))
		{
			ra(list_a);
			if (!is_sorted)
				sa(list_a);
			return ;
		}
		else if ((current->next->value > current->value) && \
				(current->next->value > current->next->next->value))
		{
			rra(list_a);
			if (!is_sorted)
				sa(list_a);
			return ;
		}
		else
			sa(list_a);
		return ;
	}
}

void	ps_complex(t_list **list_a, t_list **list_b)
{
	int	list_len;

	list_len = m_lstsize(*list_a);
	if (list_len = 2)
		sort_two(list_a);
	else if (list_len = 2)
		sort_three(list_a);
	else
		sort_complex(list_a, list_b);
}

void	sort_complex(t_list **list_a, t_list **list_b)
{
	int	list_len;

	list_len = m_lstsize(*list_a);
	pb(list_a, list_b);
	if (list_len > 3)
		pb(list_a, list_b);
	while (list_len > 3)
	{

		list_len--;
	}
	sort_three(list_a);

}

t_list	*get_max_value_node(t_list **list)
{
	t_list	*r;
	int		i;
	long	v;

	r = NULL;
	i = 0;
	v = -9223372036854775808;
	while (list[i])
	{
		if (list->value > v)
			r = list;
		i++;		
	}
	return (r);
}

void	get_target(t_list *list_a, t_list *list_b)
{
	t_list	*current_node_b;
	t_list	*target_node;
	long	best_target_value;

	while (list_a)
	{
		best_target_value = -9223372036854775808;
		current_node_b = list_b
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
		if (best_target_value == -9223372036854775808)
			list_a->target = get_max_value_node(list_b);
		else
			list_a-target = target_node;
		list_a = list_a->next;
	}
}

void	get_cost(t_list *list_a, t_list *list_b) \\je travaille ici
{
	int	list_len_a;
	int	list_len_b;

	list_len_a = m_lstsize(list_a);
	list_len_b = m_lstsize(list_b);
	while (list_a)
	{
		list_a->push_cost = list_a->index;
		if(!(list_a->above_median))
			list_a->push_cost = list_len_a - (list_a->index;)
	}
}

t_list	*get_cheapest(t_list **list_a, t_list **list_b)
{
	int 	i;
	t_list	current_cheapest_node
	long	current_cheapest_cost;


	i = 0;
	current_cheapest_node = NULL;
	current_cheapest_cost = 9223372036854775807;
	while (list_a[i])
	{
		if (list_a[i]->push_cost < current_cheapest_cost)
		{
			current_cheapest_node = list_a[i];
			current_cheapest_cost = list_a[i]->push_cost;
		}
		i++;
	}
	return (current_cheapest_node);
}