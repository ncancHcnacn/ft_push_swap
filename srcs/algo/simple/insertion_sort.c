/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 17:42:40 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/07 18:52:26 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/ps.h"

int	ins_get_lowest_value(t_list *stacka)
{
	t_list	*ptr;
	int		min;

	//RAJOUTER DES CAS ERREURS
	ptr = stacka->next;
	min = stacka->value;
	while (ptr)
	{
		if (ptr->value < min)
			min = ptr->value;
		ptr = ptr->next;
	}
	return (min);
}

void	insertion_sort(t_list *stacka, t_list *stackb, t_config *config)
{
	(void)stackb;
	int	min;

	min = ins_get_lowest_value(stacka);
	while (stacka->value != min)
		ra(stacka, config);
	return ;
}
