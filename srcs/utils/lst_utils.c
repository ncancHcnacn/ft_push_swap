/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 18:47:38 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/12 16:13:44 by ncanchel         ###   ########.fr       */
/*   Updated: 2026/11/06 11:50:10 by comaheux         ###   ########.fr       */
/*   Updated: 2026/11/06 11:50:10 by comaheux         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static t_list	*m_lstnew(const char *content, int index)
{
	t_list	*new_node;
	long	value;

	if (!content || !m_is_digit(content))
		return (NULL);
	value = m_atoi(content);
	if (value > 2147483647 || value < -2147483648)
		return (NULL);
	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->next = NULL;
	new_node->target = NULL;
	new_node->prev = NULL;
	new_node->index = index;
	new_node->mediane = 0;
	new_node->to_push = 0;
	new_node->rank = 0;
	new_node->value = value;
	return (new_node);
}

static void	m_lstadd_back(t_list **lst, t_list *new)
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

t_list	*m_lstcreator(char **av)
{
	t_list	*stacka;
	t_list	*new_node;
	int		i;

	stacka = NULL;
	i = 0;
	if (!av || !av[0])
		return (NULL);
	while (av[i])
	{
		new_node = m_lstnew(av[i], i);
		if (!new_node)
			return (free_stacks(stacka, NULL), NULL);
		m_lstadd_back(&stacka, new_node);
		i++;
	}
	return (stacka);
}
