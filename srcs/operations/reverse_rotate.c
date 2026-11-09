/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:22:07 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 01:54:46 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static	void	reverse_rotate(t_list **stack)
{
	t_list	*last;

	if (!*stack || !(*stack)->next)
		return ;
	last = *stack;
	while (last->next)
		last = last->next;
	last->prev->next = NULL;
	last->prev = NULL;
	last->next = *stack;
	(*stack)->prev = last;
	*stack = last;
	return ;
}

void	rra(t_list **stacka, t_config *config)
{
	reverse_rotate(stacka);
	config->rra_t += 1;
	m_printf(STDOUT, "rra\n");
	return ;
}

void	rrb(t_list **stackb, t_config *config)
{
	reverse_rotate(stackb);
	config->rrb_t += 1;
	m_printf(STDOUT, "rrb\n");
	return ;
}

void	rrr(t_list **stacka, t_list **stackb, t_config *config)
{
	reverse_rotate(stacka);
	reverse_rotate(stackb);
	config->rrr_t += 1;
	m_printf(STDOUT, "rrr\n");
	return ;
}
