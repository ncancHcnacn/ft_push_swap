/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 00:47:38 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/08 23:08:25 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

int	sort_get_size(t_list **stack)
{
	t_list	*ptr;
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

int	sort_get_lower(t_list **stack)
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

int	sort_get_higher(t_list **stack)
{
	t_list	*ptr;
	int		max;

	ptr = (*stack)->next;
	max = (*stack)->value;
	while (ptr)
	{
		if (ptr->value > max)
			max = ptr->value;
		ptr = ptr->next;
	}
	return (max);
}

int	sort_get_pos(t_list **stack, int min)
{
	t_list	*ptr;
	int		index;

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

int	m_sqrt(int nb)
{
	int	i;

	if (nb <= 0)
		return (0);
	i = 1;
	while (i * i <= nb)
	{
		if (i * i == nb)
			return (i);
		i++;
	}
	return (i - 1);
}
