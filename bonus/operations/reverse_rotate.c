/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:00:48 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 19:01:24 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/checker.h"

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

void	rra(t_list **stacka)
{
	reverse_rotate(stacka);
	return ;
}

void	rrb(t_list **stackb)
{
	reverse_rotate(stackb);
	return ;
}

void	rrr(t_list **stacka, t_list **stackb)
{
	reverse_rotate(stacka);
	reverse_rotate(stackb);
	return ;
}

