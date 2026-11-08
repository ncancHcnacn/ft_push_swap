/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_manager.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 15:03:50 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 00:26:25 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static int	flags_checker(const char *flag)
{
	return ((!m_strcmp(flag, "--simple"))
		|| (!m_strcmp(flag, "--medium"))
		|| (!m_strcmp(flag, "--complex"))
		|| (!m_strcmp(flag, "--adaptative")));
}

void	free_stacks(t_list *a, t_list *b)
{
	t_list	*tmp;
	if (b)
		free(b);
	while (a)
	{
		tmp = a;
		a = a->next;
		free(tmp);
	}
	return ;
}


static void	config_init(t_config *config)
{
	config->starting_index = 1;
	config->bench = FALSE;
	config->method = "--adaptative";
	config->disorder = 0;
	config->opp_t = 0;
	config->size = 0;
	config->sa_t = 0;
	config->sb_t = 0;
	config->ss_t = 0;
	config->pa_t = 0;
	config->pb_t = 0;
	config->ra_t = 0;
	config->rb_t = 0;
	config->rr_t = 0;
	config->rra_t = 0;
	config->rrb_t = 0;
	config->rrr_t = 0;
	return ;
}

void	flags_getter(int ac, char **av, t_config *config)
{
	config_init(config);
	while (config->starting_index < ac)
	{
		if (!m_strcmp(av[config->starting_index], "--bench"))
			config->bench = TRUE;
		else if (flags_checker(av[config->starting_index]))
			config->method = av[config->starting_index];
		else
			break ;
		config->starting_index += 1;
	}
}

t_list	*get_data(t_config *config, char **av)
{
	t_list	*stacka;

	stacka = NULL;
	if (!av[config->starting_index])
		return (free_stacks(stacka, NULL), NULL);
	if (av[config->starting_index + 1] == NULL)
	{
		stacka = m_lstcreator(m_split(av[config->starting_index], ' '));
		if (!stacka)
			return (free_stacks(stacka, NULL), NULL);
	}
	else
	{
		stacka = m_lstcreator(av + config->starting_index);
		if (!stacka)
			return (free_stacks(stacka, NULL), NULL);
	}
	return (stacka);
}
