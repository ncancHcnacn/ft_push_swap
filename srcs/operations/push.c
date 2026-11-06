/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:21:33 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 16:30:56 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

void	pa(t_list *stacka, t_list *stackb, t_config *config) //NON TEST
{
	t_list	*tmp;

	if (!stackb)
		return ;
	tmp = stackb->next;
	m_lstadd_front(&stacka, stackb);
	tmp->prev = NULL;
	config->pa_t += 1;
	m_printf(STDOUT, "pa\n");
	 return ;
}

void	pb(t_list *stacka, t_list *stackb, t_config *config) //NON TEST
{
	t_list	*tmp;

	if (!stacka)
		return ;
	tmp = stacka->next;
	m_lstadd_front(&stackb, stacka);
	tmp->prev = NULL;
	config->pb_t += 1;
	m_printf(STDOUT, "pb\n");
	return ;
}
