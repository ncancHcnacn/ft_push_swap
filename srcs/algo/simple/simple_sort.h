/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 15:58:07 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/13 13:07:46 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMPLE_SORT_H
# define SIMPLE_SORT_H
//INCLUDES
# include "../../../includes/ps.h"
//PROTOTYPES
//UTILS
void	sort_three(t_list **stacka, t_config *config);
void	min_on_top(t_list **stacka, t_config *config);
t_list	*find_max(t_list *stackb);
void	find_target_b(t_list *stacka, t_list *stackb);
t_list	*find_min(t_list *stacka);
void	from_a_to_b(t_list **stacka, t_list **stackb, t_config *config);
void	from_b_to_a(t_list **stacka, t_list **stackb, t_config *config);
void	pre_push(t_list **a, t_list **b, t_list *the_one, t_config *config);
t_list	*get_the_one(t_list *stackx);
void	find_the_one(t_list *stackx);
void	get_position(t_list *stack_x);
void	set_up(t_list	*stacka, t_list	*stackb, int selector);
void	cost_setup(t_list *stacka, t_list *stackb);
void	find_target_a(t_list	*stacka, t_list	*stackb);
void	for_the_norm(int *x, int *y);
void	for_the_normbis(int *x, int *y);
#endif
