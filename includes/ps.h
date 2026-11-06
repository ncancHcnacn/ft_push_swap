/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:23:46 by ncanchel          #+#    #+#             */
<<<<<<< Updated upstream
<<<<<<< Updated upstream
/*   Updated: 2026/11/06 11:50:24 by ncanchel         ###   ########.fr       */
=======
/*   Updated: 2026/11/06 11:49:17 by comaheux         ###   ########.fr       */
>>>>>>> Stashed changes
=======
/*   Updated: 2026/11/06 11:49:17 by comaheux         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#ifndef PS_H
# define PS_H

//INCLUDES
# include <unistd.h>
# include <stdlib.h>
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

typedef struct	s_config
{
	int		bench;
	char	*method;
	int		disorder;
	int		total_op;
	int		starting_index;
	int		size;
	int		sa_total;
	int		sb_total;
	int		ss_total;
	int		pa_total;
	int		pb_total;
	int		ra_total;
	int		rb_total;
	int		rr_total;
	int		rra_total;
	int		rrb_total;
	int		rrr_total;
}	t_config;

typedef	struct	s_list
{
	int				value;
	int				index;
	int				priority;
	struct	s_list	*next;
	struct	s_list	*prev;
}	t_list;

//UTILS
//BASIC_UTILS
int		m_strcmp(const char *s1, const char *s2);
int		m_atoi(const char *str);
int		m_is_digit(const char	*content);
//LST_UTILS
t_list	*m_lstnew(const char *content, int index);
void	m_lstadd_back(t_list **lst, t_list *new);
t_list	*m_lstcreator(char **av);
int		m_lstduplicata_checker(t_list *lst);
//PRINT_UTILS
void	pstr(const char *str, int fd);
void	pint(int nbr, int fd);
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
#endif
