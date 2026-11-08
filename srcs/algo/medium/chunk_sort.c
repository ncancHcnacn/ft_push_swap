/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 00:45:40 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/08 21:46:48 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

static void	ch_get_rank(t_list **stack)
{
	int	k;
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

static	int	ch_get_higherrank_pos(t_list **stackb)
{
	t_list *ptr;
	int		higher_rank;
	int		pos;

	ptr = *stackb;
	higher_rank = sort_get_size(stackb) - 1;
	pos = 0;
	while (ptr->rank != higher_rank)
	{
		ptr = ptr->next;
		pos++;
	}
	return (pos);
}

static void	ch_move_chunk(int	pos, t_list **stackb, t_config *config)
{
	int	x_rotate;

	if ((sort_get_size(stackb)) - pos <= pos)
	{
		x_rotate = sort_get_size(stackb) - pos;
		while (x_rotate > 0)
		{
			rrb(stackb, config);
			x_rotate--;
		}
	}
	else
	{
		x_rotate = pos;
		while (x_rotate > 0)
		{
			rb(stackb, config);
			x_rotate--;
		}
	}
	return ;
}

static void	ch_get_chunk_back(t_list **stacka, t_list **stackb, t_config *config)
{
	int	size;
	int	pos;

	size = sort_get_size(stackb);
	pos = 0;
	while (*stackb)
	{
		pos = ch_get_higherrank_pos(stackb);
		ch_move_chunk(pos, stackb, config);
		pa(stacka, stackb, config);
		size--;
	}
	return ;
}

void	chunk_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	int	min;
	int	max;
	int	chunk_nbr;
	int	chunk_size;

	ch_get_rank(stacka);
	chunk_size = 10;
	chunk_nbr = (sort_get_size(stacka) / chunk_size);
	min = 0;
	max = chunk_size - 1;
	while (*stacka)
	{
		if (max == (sort_get_size(stackb) - 1))
		{
			min += chunk_size;
			max += chunk_size;
		}
		if ((*stacka)->rank <= max && (*stacka)->rank >= min)
			pb(stacka, stackb, config);
		else
			ra(stacka, config);
	}
	ch_get_chunk_back(stacka, stackb, config);
	return ;
}
