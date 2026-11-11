/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 00:11:04 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/11 00:59:36 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"
#include "medium_sort.h"

void	ra_to_rr(t_list **a, t_list **b, t_config *cfg, t_chunk *ch)
{
	if (ch->waited_rb == TRUE)
	{
		rr(a, b, cfg);
		ch->waited_rb = FALSE;
	}
	else
		ra(a, cfg);
	return ;
}

void	clean_when_three(t_list **stack, t_config *config)
{
	if (sort_get_size(stack) == 3)
	{
		low_list_sort_three(stack, config);
		return ;
	}
	else
		return ;
}

void	rb_manager(t_list **b, t_config *cfg, t_chunk *ch)
{
	if (ch->waited_rb == TRUE)
	{
		rb(b, cfg);
		ch->waited_rb = FALSE;
	}
	return ;
}
