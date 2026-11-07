/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:23:46 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/08 00:02:34 by ncanchel         ###   ########.fr       */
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
typedef struct	s_config
{
	int		bench;
	char	*method;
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
typedef	struct	s_list
{
	int				value;
	int				index;
	int				priority;
	struct	s_list	*next;
	struct	s_list	*prev;
}	t_list;

//PROTOTYPE
//BASIC_UTILS
int		m_strcmp(const char *s1, const char *s2);
int		m_atoi(const char *str);
int		m_is_digit(const char	*content);
//LST_UTILS
t_list	*m_lstnew(const char *content, int index);
void	m_lstadd_back(t_list **lst, t_list *new);
t_list	*m_lstcreator(char **av);
int		m_lstduplicata_checker(t_list *lst);
void	m_lstadd_front(t_list **lst, t_list *new);
t_list	*m_lstlast(t_list *lst);
//FLAGS_MANAGER
int		flags_checker(const char *flag);
void	flags_getter(int ac, char **av, t_config *config);
//DISORDER
int		compute_disorder(t_list *stacka);
//STACK_CREATION
t_list	*get_data(t_config *config, char **av);
//SPLIT_UTILS
int		is_sep(char c, char *charset);
int		count_words(char *str, char *charset);
char	*get_words(char *str, char *charset);
char	**tab_creator_split(char *str, char *charset);
char	**m_split(char *str, char *charset);
//PRINTF_UTILS
int		m_printf(int fd, const char *format, ...);
int		format_exe(int fd, va_list args, const char c);
int		m_putchar(const char c, int fd);
int		m_putstr(const char *str, int fd);
int		m_putnbr(long long x, int fd);
int		m_putunnbr(unsigned int x, int fd);
int		m_puthexa(const char format, unsigned long x, int fd);
int		m_putadr(void *adr, int fd);
int		m_putfloat(int x, int fd);
//BENCH
void	config_init(t_config *config);
void	bench_exe(t_config *config);
//OPERATIONS
void	swap(t_list **stack);
void	push(t_list **stacka, t_list **stackb);
void	rotate(t_list **stack);
void	reverse_rotate(t_list **stack);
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
int		sel_get_size(t_list **stack);
int		sel_get_lower(t_list **stack);
int		sel_get_pos(t_list **stack, int min);
void	selection_sort(t_list **stacka, t_list **stackb, t_config *config);
void	insertion_sort(t_list **stacka, t_list **stackb, t_config *config);
// A VOIR COMMENT FAIRE POUR LE ROTATE / REVERSE ROTATE
#endif
