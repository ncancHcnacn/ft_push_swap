/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   tri.h                                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: SGanbaat <sganbaat@student.42lehavre.fr>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/06 05:40:24 by SGanbaat         #+#    #+#              */
/*   Updated: 2026/11/06 07:51:32 by SGanbaat        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef TRI_H
# define TRI_H

# include "ps.h"

typedef struct s_list
{
	int		value;
	int		index;
	long	push_cost;
	int		cheapest;
	int		above_mediane;
	t_list	prev;
	t_list	next;
	t_list	target;

}	t_list;

#endif
