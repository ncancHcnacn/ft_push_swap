/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:23:46 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/04 19:07:26 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_H
# define PS_H

//INCLUDES
# include <unistd.h>
# include <stdlib.h>

//DEFINES
# ifndef STDIN
#  define STDIN 0
# endif
# ifndef STDOUT
#  define STDOUT 1
# endif
# ifndef STDERR
#  define STDERR 2
# endif


typedef	struct	s_list
{
	int				*value;
	int				*priority;
	struct	s_list	*next;
	struct	s_list	*before;
}	t_list;

//PROTOTYPES
//DISORDER
int		compute_disorder(int *mat);
//UTILS
int		m_strcmp(const char *s1, const char *s2);
//LST UTILS
t_list	*m_lstnew(int value);
void	m_lstadd_front(t_list **lst, t_list *new);
void	m_lstadd_back(t_list **lst, t_list *new);
int		m_lstsize(t_list *lst);
t_list	*m_lstlast(t_list *lst);
//PRINT UTILS
void	pstr(const char *str, int fd);
void	pint(int nbr, int fd);

#endif
