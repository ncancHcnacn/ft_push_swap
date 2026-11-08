/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   method_selection.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 23:02:08 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/08 23:05:15 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

int	compute_disorder(t_list *stacka)
{
	int		mistakes;
	int		total_pairs;
	t_list	*i;
	t_list	*j;

	mistakes = 0;
	total_pairs = 0;
	i = stacka;
	while (i)
	{
		j = i->next;
		while (j)
		{
			total_pairs++;
			if (i->value > j->value)
				mistakes++;
			j = j->next;
		}
		i = i->next;
	}
	if (total_pairs == 0)
		return (0);
	return ((mistakes * 10000) / total_pairs);
}

int	m_lstduplicata_checker(t_list *lst)
{
	t_list	*i;
	t_list	*j;

	if (!lst)
		return (0);
	i = lst;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (j->value == i->value)
				return (0);
			j = j->next;
		}
		i = i->next;
	}
	return (1);
}
