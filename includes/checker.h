/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 18:57:05 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 20:32:21 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_H
# define CHECKER_H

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
//PROTOTYPES
//OPERATIONS
void	sa(t_list **stacka);
void	sb(t_list **stackb);
void	ss(t_list **stacka, t_list **stackb);
void	pa(t_list **stacka, t_list **stackb);
void	pb(t_list **stacka, t_list **stackb);
void	ra(t_list **stacka);
void	rb(t_list **stackb);
void	rr(t_list **stacka, t_list **stackb);
void	rra(t_list **stacka);
void	rrb(t_list **stackb);
void	rrr(t_list **stacka, t_list **stackb);
//GNL
char	*get_next_line(int fd);
//PRINTF
int		m_printf(int fd, const char *format, ...);
//UTILS
void	m_free_split(char **tab);
int		m_strcmp(const char *s1, const char *s2);
long	m_atoi(const char *str);
int		m_is_digit(const char *content);
void	free_stacks(t_list *stacka, t_list *stackb);
long	compute_disorder(t_list *stack);
int		m_lstduplicata_checker(t_list *lst);
//STACK CREATION
t_list	*m_lstcreator(char **av);
t_list	*get_data(char **av);
char	**m_split(const char *str, const char c);



#endif
