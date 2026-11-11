/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_utils1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 22:27:32 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/11 01:00:35 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "medium_sort.h"
#include "../../../includes/ps.h"

void	get_rank(t_list **stack)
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

void	chunk_init(t_chunk *chunk, t_list **a)
{
	get_rank(a);
	chunk->chunk_size = chunk_size_getter(a);
	chunk->limit = sort_get_size(a) - 4;
	chunk->min = 0;
	chunk->max = chunk->chunk_size - 1;
	if (chunk->max > chunk->limit)
		chunk->max = chunk->limit;
	chunk->offset = chunk->max;
	chunk->waited_rb = FALSE;
	chunk->waited_ra = FALSE;
}

void	update_chunk(t_list **b, t_chunk *ch)
{
	if (ch->max == (sort_get_size(b) - 1))
	{
		ch->min += ch->chunk_size;
		ch->max += ch->chunk_size;
		if (ch->max > ch->limit)
			ch->max = ch->limit;
	}
	return ;
}

int	get_highrank_pos(t_list **stack)
{
	t_list	*ptr;
	int		higher_rank;
	int		pos;

	ptr = *stack;
	higher_rank = sort_get_size(stack) - 1;
	pos = 0;
	while (ptr->rank != higher_rank)
	{
		ptr = ptr->next;
		pos++;
	}
	return (pos);
}

int	rotate_decider(t_list **a, t_chunk *ch)
{
	t_list	*ptr;
	int		pos;

	ptr = *a;
	pos = 0;
	while (ptr)
	{
		pos++;
		if (ptr->rank >= ch->min && ptr->rank <= ch->max)
			break ;
		ptr = ptr->next;
	}
	if (pos <= (sort_get_size(a) / 2))
		return (1);
	else
		return (0);
}
