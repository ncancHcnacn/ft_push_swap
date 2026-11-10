/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 15:10:31 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/10 19:28:02 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

static void	ra_get_rank(t_list **stack)
{
	int		k;
	t_list	*i;
	t_list	*j;

	i = *stack;
	while (i)
	{
		k = 0;
		j = *stack;
		while (j)
		{
			if (i->value > j->value)
				k++;
			j = j->next;
		}
		i->rank = k;
		i = i->next;
	}
	return ;
}

static int	ra_get_max_bit(int size)
{
	int	max_bit;

	max_bit = 0;
	while (((size - 1) >> max_bit) != 0)
		max_bit++;
	return (max_bit);
}

void	complex_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	int	size;
	int	max_bit;
	int	bit;
	int	i;

	size = sort_get_size(stacka);
	if (size <= 3)
	{
		low_list_sort(stacka, stackb, config);
		return ;
	}
	ra_get_rank(stacka);
	max_bit = ra_get_max_bit(size);
	bit = 0;
	while (bit < max_bit)
	{
		i = 0;
		while (i < size)
		{
			if (((*stacka)->rank >> bit & 1) == 0)
				pb(stacka, stackb, config);
			else
				ra(stacka, config);
			i++;
		}
		while (*stackb)
			pa(stacka, stackb, config);
		bit++;
	}
}
