/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_manager.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 15:03:50 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 16:21:11 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static int	flags_checker(const char *flag)
{
	return ((!m_strcmp(flag, "--simple"))
		|| (!m_strcmp(flag, "--medium"))
		|| (!m_strcmp(flag, "--complex"))
		|| (!m_strcmp(flag, "--adaptive")));
}

static void	config_init(t_config *config)
{
	config->starting_index = 1;
	config->bench = FALSE;
	config->method = "--adaptive";
	config->adaptive = TRUE;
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

void	free_stacks(t_list *stacka, t_list *stackb)
{
	t_list	*tmp;

	if (stackb)
		free(stackb);
	while (stacka)
	{
		tmp = stacka;
		stacka = stacka->next;
		free(tmp);
	}
	free(stacka);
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
	char	**tab;

	if (!av[config->starting_index])
		return (NULL);
	if (av[config->starting_index + 1] == NULL)
	{
		tab = m_split(av[config->starting_index], ' ');
		if (!tab)
			return (NULL);
		stacka = m_lstcreator(tab);
		m_free_split(tab);
		if (!stacka)
			return (NULL);
	}
	else
		stacka = m_lstcreator(av + config->starting_index);
	return (stacka);
}
