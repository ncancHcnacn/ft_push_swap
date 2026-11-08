/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:21:51 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/07 21:51:40 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static	void	rotate(t_list **stack)
{
	t_list	*first;
	t_list	*last;

	if (!*stack || !(*stack)->next)
		return ;
	first = *stack;
	last = first;
	while (last->next)
		last = last->next;
	*stack = first->next;
	(*stack)->prev = NULL;
	first->next = NULL;
	first->prev = last;
	last->next = first;
	return ;
}

void	ra(t_list **stacka, t_config *config)
{
	rotate(stacka);
	config->ra_t += 1;
	m_printf(STDOUT, "ra\n");
	return ;
}

void	rb(t_list **stackb, t_config *config)
{
	rotate(stackb);
	config->rb_t += 1;
	m_printf(STDOUT, "rb\n");
	return ;
}

void	rr(t_list **stacka, t_list **stackb, t_config *config)
{
	rotate(stacka);
	rotate(stackb);
	config->rr_t += 1;
	m_printf(STDOUT, "rr\n");
	return ;
}
