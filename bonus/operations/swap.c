/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:02:20 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 21:37:30 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/checker.h"

static int	sort_get_size(t_list **stack)
{
	t_list	*ptr;
	int		size;

	size = 0;
	ptr = *stack;
	while (ptr)
	{
		size++;
		ptr = ptr->next;
	}
	return (size);
}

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

void	sa(t_list **stacka)
{
	swap(stacka);
	return ;
}

void	sb(t_list **stackb)
{
	swap(stackb);
	return ;
}

void	ss(t_list **stacka, t_list **stackb)
{
	swap(stacka);
	swap(stackb);
	return ;
}
