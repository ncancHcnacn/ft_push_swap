/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 18:47:38 by ncanchel          #+#    #+#             */
<<<<<<< Updated upstream
<<<<<<< Updated upstream
/*   Updated: 2026/11/06 12:04:16 by ncanchel         ###   ########.fr       */
=======
/*   Updated: 2026/11/06 11:50:10 by comaheux         ###   ########.fr       */
>>>>>>> Stashed changes
=======
/*   Updated: 2026/11/06 11:50:10 by comaheux         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

t_list	*m_lstnew(const char *content, int index)
{
	t_list	*new_node;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->next = NULL;
	new_node->prev = NULL;
	new_node->priority = 0;
	new_node->index = index;
	if (m_is_digit(content == 0))
		return (NULL);
	new_node->value = m_atoi(content); //AMELIORER SON PARSING
	return (new_node);
}

void	m_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*ptr;

	if (!new || !lst)
		return ;
	if (!*lst)
	{
		*lst = new;
		return ;
	}
	ptr = *lst;
	while (ptr->next != NULL)
		ptr = ptr->next;
	ptr->next = new;
	new->prev = ptr;
	return ;
}

int		m_lstduplicata_checker(t_list *lst)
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

t_list	*m_lstcreator(char **av)
{
	t_list	*stacka;
	t_list	*new_node;
	int		i;

	stacka = NULL;
	i = 0;
	while (av[i])
	{
		new_node = m_lstnew(av[i], i);
		if (!new_node)
			return (NULL);
		m_lstadd_back(&stacka, new_node);
		i++;
	}
	return (stacka);
}
