/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 00:45:40 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/11 01:01:11 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"
#include "medium_sort.h"

void	find_element(t_list **b, t_config *cfg, t_chunk *ch)
{
	int	size;

	(void)ch;
	size = sort_get_size(b);
	if (get_highrank_pos(b) <= (size / 2))
	{
		while ((*b)->rank != (size - 1))
			rb(b, cfg);
	}
	else
	{
		while ((*b)->rank != (size - 1))
			rrb(b, cfg);
	}
	return ;
}

static void	restore_stack(t_list **a, t_list **b, t_config *cfg, t_chunk *ch)
{
	while (*b)
	{
		find_element(b, cfg, ch);
		pa(a, b, cfg);
	}
	return ;
}

static	void	gen_ch(t_list **a, t_list **b, t_config *cfg, t_chunk *ch)
{
	while (sort_get_size(a) > 3)
	{
		update_chunk(b, ch);
		if ((*a)->rank >= ch->min && (*a)->rank <= ch->max)
		{
			rb_manager(b, cfg, ch);
			pb(a, b, cfg);
			if (sort_get_size(b) > 1
				&& (*b)->rank < ((ch->min + ch->max) / 2))
				ch->waited_rb = TRUE;
		}
		else
			if (rotate_decider(a, ch))
				ra_to_rr(a, b, cfg, ch);
			else
				rra(a, cfg);
	}
	clean_when_three(a, cfg);
	return ;
}

void	medium_sort(t_list **stacka, t_list **stackb, t_config *config)
{
	t_chunk	ch;

	chunk_init(&ch, stacka);
	low_list_sort(stacka, stackb, config);
	if (compute_disorder(*stacka) == 0)
		return ;
	gen_ch(stacka, stackb, config, &ch);
	restore_stack(stacka, stackb, config, &ch);

	return ;
}
