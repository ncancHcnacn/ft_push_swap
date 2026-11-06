/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:21:01 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 16:28:31 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

void	sa(t_list *stacka, t_config *config)
{
	int	tmp1;
	int tmp2;

	tmp1 = stacka->value;
	stacka = stacka->next;
	tmp2 = stacka->value;
	stacka = stacka->prev;
	stacka->value = tmp2;
	stacka = stacka->next;
	stacka->value = tmp1;
	config->sa_t += 1;
	m_printf(STDOUT, "sa\n");
	return ;
}

void	sb(t_list *stackb, t_config *config)
{
	int	tmp1;
	int	tmp2;

	tmp1 = stackb->value;
	stackb = stackb->next;
	tmp2 = stackb->value;
	stackb = stackb->prev;
	stackb->value = tmp2;
	stackb = stackb->next;
	stackb->value = tmp1;
	config->sb_t += 1;
	m_printf(STDOUT, "sb\n");
	return ;
}

void	ss(t_list *stacka, t_list *stackb, t_config *config)
{
	int	tmp1;
	int	tmp2;


	tmp1 = stacka->value;
	stacka = stacka->next;
	tmp2 = stacka->value;
	stacka = stacka->prev;
	stacka->value = tmp2;
	stacka = stacka->next;
	stacka->value = tmp1;
	tmp1 = stackb->value;
	stackb = stackb->next;
	tmp2 = stackb->value;
	stackb = stackb->prev;
	stackb->value = tmp2;
	stackb = stackb->next;
	stackb->value = tmp1;
	config->ss_t += 1;
	m_printf(STDOUT, "ss\n");
	return ;

}
