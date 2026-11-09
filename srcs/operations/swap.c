/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:21:01 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 21:38:06 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static	void	swap(t_list **stacka)
{
	int	tmp;

	if (!*stacka || (sort_get_size(stacka) < 2))
		return ;
	tmp = (*stacka)->value;
	(*stacka)->value = (*stacka)->next->value;
	(*stacka)->next->value = tmp;
	return ;
}

void	sa(t_list **stacka, t_config *config)
{
	swap(stacka);
	config->sa_t += 1;
	m_printf(STDOUT, "sa\n");
	return ;
}

void	sb(t_list **stackb, t_config *config)
{
	swap(stackb);
	config->sb_t += 1;
	m_printf(STDOUT, "sb\n");
	return ;
}

void	ss(t_list **stacka, t_list **stackb, t_config *config)
{
	swap(stacka);
	swap(stackb);
	config->ss_t += 1;
	m_printf(STDOUT, "ss\n");
	return ;
}
