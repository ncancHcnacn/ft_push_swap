/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:21:51 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/07 17:19:32 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

void	ra(t_list *stacka, t_config *config)
{
	t_list	*ptr;
	int		first_value;

	if (!stacka || !stacka->next)
		return ;
	first_value = stacka->value;
	ptr = stacka;
	while (ptr->next != NULL)
	{
		ptr->value = ptr->next->value;
		ptr = ptr->next;
	}
	ptr->value = first_value;
	config->ra_t += 1;
	m_printf(STDIN, "ra\n");
	return ;
}

void	rb(t_list *stackb, t_config *config)
{
	ra(stackb, config);
	config->rb_t += 1;
	m_printf(STDIN, "rb\n");
	return ;
}

void	rr(t_list *stacka, t_list *stackb, t_config *config)
{
	ra(stacka, config);
	rb(stackb, config);
	config->rr_t += 1;
	m_printf(STDIN, "rr\n");
	return ;
}
