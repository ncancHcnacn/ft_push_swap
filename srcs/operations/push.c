/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:21:33 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 16:00:44 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

void	pa(t_list *stacka, t_list *stackb) //NON TEST
{
	t_list	tmp;

	if (!stackb)
		return ;
	tmp = stackb->next;
	m_lstadd_front(&stacka, stackb);
	tmp->prev = NULL;
	 return ;
}

void	pb(t_list *stacka, t_list *stackb) //NON TEST
{
	t_list	tmp;

	if (!stacka)
		return ;
	tmp = stacka->next;
	m_lstadd_front(&stackb, stacka);
	tmp->prev = NULL;
	return ;
}
