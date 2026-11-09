/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 18:59:40 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 19:00:30 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/checker.h"

static void	push(t_list **stacka, t_list **stackb)
{
	t_list	*tmp;

	if (!*stackb)
		return ;
	tmp = *stackb;
	*stackb = (*stackb)->next;
	if (*stackb)
		(*stackb)->prev = NULL;
	tmp->next = *stacka;
	if (*stacka)
		(*stacka)->prev = tmp;
	tmp->prev = NULL;
	*stacka = tmp;
	return ;
}

void	pa(t_list **stacka, t_list **stackb)
{
	push(stacka, stackb);
	return ;
}

void	pb(t_list **stacka, t_list **stackb)
{
	push(stackb, stacka);
	return ;
}

