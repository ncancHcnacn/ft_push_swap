/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:21:33 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/07 22:01:06 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static 	void	push(t_list **stacka, t_list **stackb)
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

void	pa(t_list **stacka, t_list **stackb, t_config *config)
{
	push(stacka, stackb);
	config->pa_t += 1;
	m_printf(STDOUT, "pa\n");
	 return ;
}

void	pb(t_list **stacka, t_list **stackb, t_config *config)
{
	push(stackb, stacka);
	config->pb_t += 1;
	m_printf(STDOUT, "pb\n");
	return ;
}
