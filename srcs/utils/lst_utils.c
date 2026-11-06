/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 18:47:38 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/05 18:59:06 by ncanchel         ###   ########.fr       */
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

int	m_lstsize(t_list *lst)
{
	int	i;

	i = 0;
	while (lst)
	{
		i++;
		lst = lst->next;
	}
	return (i);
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
