/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:01:37 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 19:02:13 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/checker.h"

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

void	ra(t_list **stacka)
{
	rotate(stacka);
	return ;
}

void	rb(t_list **stackb)
{
	rotate(stackb);
	return ;
}

void	rr(t_list **stacka, t_list **stackb)
{
	rotate(stacka);
	rotate(stackb);
	return ;
}

