/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:42:40 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/08 00:06:50 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

int	ins_get_size(t_list **stack)
{
	t_list *ptr;
	int		size;

	size = 0;
	ptr = *stack;
	while (ptr)
	{
		size++;
		ptr = ptr->next;
	}
	return (size);
}

int	ins_get_lower(t_list **stack)
{
	t_list	*ptr;
	int		min;

	ptr = (*stack)->next;
	min = (*stack)->value;
	while (ptr)
	{
		if (ptr->value < min)
			min = ptr->value;
		ptr = ptr->next;
	}
	return (min);
}

int	ins_get_pos(t_list **stack, int min)
{
	t_list *ptr;
	int	index;

	index = 0;
	ptr = *stack;
	while (ptr)
	{
		if (ptr->value == min)
			return (index);
		index++;
		ptr = ptr->next;
	}
	return (index);
}

void	insertion_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	int	min;
	int	size;
	int	pos;

	if (!*stacka)
		return ;
	size = ins_get_size(stacka);
	while (*stacka)
	{
		min = ins_get_lower(stacka);
		pos = ins_get_pos(stacka, min);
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
