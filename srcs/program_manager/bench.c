/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 15:02:35 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/06 16:48:21 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

void	config_init(t_config *config)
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

void	bench_exe(t_config *config)
{
	if (!config)
		return ;
	config->opp_t = config->sa_t + config->sb_t + config->ss_t + config->pa_t
		+ config->pb_t + config->ra_t + config->rb_t + config->rr_t
		+ config->rra_t + config->rrb_t + config->rrr_t;
	m_printf(STDERR, "[bench] disorder: %f\n", config->disorder);
	if (!m_strcmp(config->method, "--simple"))
		m_printf(STDERR, "[bench] strategy: Simple / O(n^2)\n");
	if (!m_strcmp(config->method, "--medium"))
		m_printf(STDERR, "[bench] strategy: Medium / O(n√n)\n");
	if (!m_strcmp(config->method, "--complex"))
		m_printf(STDERR, "[bench] strategy: Complex / O(n log n)\n");
	//FAIRE LE CAS ADAPTATIF PLUS TARD DANS LE CODE
	m_printf(STDERR, "[bench] total_ops: %d\n", config->opp_t);
	m_printf(STDERR, "[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n",
			config->sa_t, config->sb_t, config->ss_t, config->pa_t,
			config->pb_t);
	m_printf(STDERR, "[bench] ra:  %d  rb  %d  rr:  %d  rra:  %d",
			config->ra_t, config->rb_t, config->rr_t, config->rra_t);
	m_printf(STDERR, "  rrb:  %d  rrr:  %d\n", config->rrb_t, config->rrr_t);
	return ;
}
