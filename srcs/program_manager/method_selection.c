/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   method_selection.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 23:02:08 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/12 17:58:47 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

long	compute_disorder(t_list *stacka)
{
	long		mistakes;
	long		total_pairs;
	t_list		*i;
	t_list		*j;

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
	if (total_pairs == 0 || mistakes == 0)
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

static void	adaptive_sort(t_list **a, t_list **b, t_config *cfg)
{
	if (cfg->disorder >= 0 && cfg->disorder < 2000)
	{
		cfg->method = "--adaptive";
		cfg->method2 = "--simple";
		simple_sort(a, b, cfg);
		return ;
	}
	if (cfg->disorder >= 2000 && cfg->disorder < 5000)
	{
		cfg->method = "--adaptive";
		cfg->method2 = "--medium";
		medium_sort(a, b, cfg);
		return ;
	}
	if (cfg->disorder >= 5000 && cfg->disorder <= 10000)
	{
		cfg->method = "--adaptive";
		cfg->method2 = "--complex";
		complex_sort(a, b, cfg);
		return ;
	}
	return ;
}

void	method_selection(t_list **a, t_list **b, t_config *cfg)
{
	cfg->disorder = compute_disorder(*a);
	if (cfg->disorder == 0)
		return ;
	if (!m_strcmp(cfg->method, "--simple"))
	{
		simple_sort(a, b, cfg);
		return ;
	}
	if (!m_strcmp(cfg->method, "--medium"))
	{
		medium_sort(a, b, cfg);
		return ;
	}
	if (!m_strcmp(cfg->method, "--complex"))
	{
		complex_sort(a, b, cfg);
		return ;
	}
	else
	{
		adaptive_sort(a, b, cfg);
		return ;
	}
}
