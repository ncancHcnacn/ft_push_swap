/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 22:36:04 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/11 01:02:52 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MEDIUM_SORT_H
# define MEDIUM_SORT_H

//INCLUDES
# include "../../../includes/ps.h"

typedef struct s_chunk
{
	int		chunk_size;
	int		min;
	int		max;
	int		limit;
	int		offset;
	int		waited_rb;
	int		waited_ra;
}			t_chunk;

//UTILS
void	get_rank(t_list **stack);
void	chunk_init(t_chunk *chunk, t_list **a);
int		get_highrank_pos(t_list **stack);
void	update_chunk(t_list **b, t_chunk *ch);
void	find_element(t_list **b, t_config *cfg, t_chunk *ch);
int		rotate_decider(t_list **a, t_chunk *ch);
void	ra_to_rr(t_list **a, t_list **b, t_config *cfg, t_chunk *ch);
void	rb_manager(t_list **b, t_config *cfg, t_chunk *ch);

#endif
