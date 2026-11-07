/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:22:07 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/07 17:22:36 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

t_list	*m_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
		lst = lst->next;
	return (lst);
}

void	rra(t_list *stacka, t_config *config)
{
	t_list	*ptr;
	int		last_value;

	if (!stacka || !stacka->next)
		return ;
	  ptr = m_lstlast(stacka);
	  last_value = ptr->value;
	while (ptr->prev != NULL)
	{
		ptr->value = ptr->prev->value;
		ptr = ptr->prev;
	}
	ptr->value = last_value;
	config->rra_t += 1;
	m_printf(STDIN, "rra\n");
	return ;
}

void	rrb(t_list *stackb, t_config *config)
{
	rra(stackb, config);
	config->rrb_t += 1;
	m_printf(STDIN, "rrb\n");
	return ;
}

void	rrr(t_list *stacka, t_list *stackb, t_config *config)
{
	rra(stacka, config);
	rrb(stackb, config);
	config->rrr_t += 1;
	m_printf(STDIN, "rrr\n");
	return ;

}
