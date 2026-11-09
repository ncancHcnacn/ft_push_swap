/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:08:52 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 20:59:53 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/checker.h"
#include "utils/gnl_utils/gnl.h"

static int	is_an_operation(char *line)
{
	if (!line)
		return (0);
	if (!m_strcmp(line, "sa\n"))
		return (1);
	if (!m_strcmp(line, "sb\n"))
		return (1);
	if (!m_strcmp(line, "ss\n"))
		return (1);
	if (!m_strcmp(line, "pa\n"))
		return (1);
	if (!m_strcmp(line, "pb\n"))
		return (1);
	if (!m_strcmp(line, "ra\n"))
		return (1);
	if (!m_strcmp(line, "rb\n"))
		return (1);
	if (!m_strcmp(line, "rr\n"))
		return (1);
	if (!m_strcmp(line, "rra\n"))
		return (1);
	if (!m_strcmp(line, "rrb\n"))
		return (1);
	if (!m_strcmp(line, "rrr\n"))
		return (1);
	return (0);
}

static void	do_operation(t_list **stacka, t_list **stackb, char *line)
{
	if (!m_strcmp(line, "sa\n"))
		sa(stacka);
	if (!m_strcmp(line, "sb\n"))
		sb(stackb);
	if (!m_strcmp(line, "ss\n"))
		ss(stacka, stackb);
	if (!m_strcmp(line, "pa\n"))
		pa(stacka, stackb);
	if (!m_strcmp(line, "pb\n"))
		pb(stacka, stackb);
	if (!m_strcmp(line, "ra\n"))
		ra(stacka);
	if (!m_strcmp(line, "rb\n"))
		rb(stackb);
	if (!m_strcmp(line, "rr\n"))
		rr(stacka, stackb);
	if (!m_strcmp(line, "rra\n"))
		rra(stacka);
	if (!m_strcmp(line, "rrb\n"))
		rrb(stackb);
	if (!m_strcmp(line, "rrr\n"))
		rrr(stacka, stackb);
	return ;
}

static int	input_reader(t_list **stacka, t_list **stackb)
{
	char	*next_line;

	next_line = get_next_line(0);
	while (next_line)
	{
		if (!is_an_operation(next_line))
		{
			free(next_line);
			return (0);
		}
		do_operation(stacka, stackb, next_line);
		free(next_line);
		next_line = get_next_line(0);
	}
	return (1);
}

int	main(int ac, char **av)
{
	t_list	*stacka;
	t_list	*stackb;
	int	disorder;

	if (ac == 1)
		return (0);
	stackb = NULL;
	stacka = get_data(av);
	disorder = compute_disorder(stacka);
	m_printf(STDOUT, "\nCOMPUTE DISORDER AVANT = %f\n", disorder);
	input_reader(&stacka, &stackb);
	disorder = compute_disorder(stacka);
	m_printf(STDOUT, "\nCOMPUTE DISORDER APRES = %f\n", disorder);
	return (0);
}
