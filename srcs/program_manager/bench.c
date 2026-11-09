/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 15:02:35 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 16:24:13 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ps.h"

static void	print_adaptive(t_config *config)
{
	char	*method;

	if (!m_strcmp(config->method, "--simple"))
		method = "O(n^2)";
	if (!m_strcmp(config->method, "--medium"))
		method = "O(n√n)";
	if (!m_strcmp(config->method, "--complex"))
		method = "O(n log n)";
	m_printf(STDERR, "[bench] strategy:");
	m_printf(STDERR, " Adaptive / %s\n", method);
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
	if (config->adaptive == TRUE)
		print_adaptive(config);
	if (!m_strcmp(config->method, "--simple") && config->adaptive == FALSE)
		m_printf(STDERR, "[bench] strategy: Simple / O(n^2)\n");
	if (!m_strcmp(config->method, "--medium") && config->adaptive == FALSE)
		m_printf(STDERR, "[bench] strategy: Medium / O(n√n)\n");
	if (!m_strcmp(config->method, "--complex") && config->adaptive == FALSE)
		m_printf(STDERR, "[bench] strategy: Complex / O(n log n)\n");
	m_printf(STDERR, "[bench] total_ops: %d\n", config->opp_t);
	m_printf(STDERR, "[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n",
		config->sa_t, config->sb_t, config->ss_t, config->pa_t,
		config->pb_t);
	m_printf(STDERR, "[bench] ra:  %d  rb  %d  rr:  %d  rra:  %d",
		config->ra_t, config->rb_t, config->rr_t, config->rra_t);
	m_printf(STDERR, "  rrb:  %d  rrr:  %d\n", config->rrb_t, config->rrr_t);
	return ;
}
