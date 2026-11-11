/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:23:46 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/11 00:34:45 by ncanchel         ###   ########.fr       */
/*   Updated: 2026/11/06 11:49:17 by comaheux         ###   ########.fr       */
/*   Updated: 2026/11/06 11:49:17 by comaheux         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_H
# define PS_H

//INCLUDES
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <stdarg.h>

//DEFINES
# ifndef TRUE
#  define TRUE 1
# endif
# ifndef FALSE
#  define FALSE 0
# endif
# ifndef STDIN
#  define STDIN 0
# endif
# ifndef STDOUT
#  define STDOUT 1
# endif
# ifndef STDERR
#  define STDERR 2
# endif
//CONFIG STRUCT
typedef struct s_config
{
	int		bench;
	char	*method;
	char	*method2;
	int		disorder;
	int		opp_t;
	int		starting_index;
	int		size;
	int		sa_t;
	int		sb_t;
	int		ss_t;
	int		pa_t;
	int		pb_t;
	int		ra_t;
	int		rb_t;
	int		rr_t;
	int		rra_t;
	int		rrb_t;
	int		rrr_t;
}	t_config;
//STACK STRUCT
typedef struct s_list
{
	int				value;
	int				index;
	int				priority;
	int				rank;
	struct s_list	*next;
	struct s_list	*prev;
}	t_list;

//PROTOTYPE
//BASIC_UTILS
int		m_strcmp(const char *s1, const char *s2);
long	m_atoi(const char *str);
int		m_is_digit(const char	*content);
//LST_UTILS
t_list	*m_lstcreator(char **av);
int		m_lstduplicata_checker(t_list *lst);
//FLAGS_MANAGER
void	flags_getter(int ac, char **av, t_config *config);
//DISORDER
long	compute_disorder(t_list *stacka);
//STACK_CREATION
t_list	*get_data(t_config *config, char **av);
//METHOD SELECTION
void	method_selection(t_list **a, t_list **b, t_config *config);
//SPLIT_UTILS
char	**m_split(char const *s, const char c);
//PRINTF_UTILS
int		m_printf(int fd, const char *format, ...);
//BENCH
void	bench_exe(t_config *config);
//FREE
void	free_stacks(t_list *stacka, t_list *stackb);
void	m_free_split(char **tab);
//OPERATIONS
void	sa(t_list **stacka, t_config *config);
void	sb(t_list **stackb, t_config *config);
void	ss(t_list **stacka, t_list **stackb, t_config *config);
void	pa(t_list **stacka, t_list **stackb, t_config *config);
void	pb(t_list **stacka, t_list **stackb, t_config *config);
void	ra(t_list **stacka, t_config *config);
void	rb(t_list **stackb, t_config *config);
void	rr(t_list **stacka, t_list **stackb, t_config *config);
void	rra(t_list **stacka, t_config *config);
void	rrb(t_list **stackb, t_config *config);
void	rrr(t_list **stacka, t_list **stackb, t_config *config);
//SELECTION SORT
int		sort_get_size(t_list **stack);
int		sort_get_lower(t_list **stack);
int		sort_get_higher(t_list **stack);
int		sort_get_pos(t_list **stack, int min);
int		m_sqrt(int nb);
void	clean_when_three(t_list **stack, t_config *config);
void	low_list_sort_three(t_list **stack, t_config *config);
void	simple_sort(t_list **stacka, t_list **stackb, t_config *config);
void	medium_sort(t_list **stacka, t_list **stackb, t_config *config);
int		chunk_size_getter(t_list **stack);
void	complex_sort(t_list **stacka, t_list **stackb, t_config *config);
void	low_list_sort(t_list **stacka, t_list **stackb, t_config *config);
#endif
