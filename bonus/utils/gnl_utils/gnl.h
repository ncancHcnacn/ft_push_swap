/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 01:16:11 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 19:22:29 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GNL_H
# define GNL_H

//INCLUDES
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

# ifndef FD_MAX
#  define FD_MAX 1024
# endif

//PROTOTYPE
char	*get_next_line(int fd);
//PROCESS
char	*m_file_reader(int fd, char *file);
char	*m_line_getter(const char *file);
char	*m_file_updater(const char *file);
//UTILS
int		m_strlen(const char *str);
char	*m_strchr(const char *str, int c);
char	*m_strjoin(const char *s1, const char *s2);

#endif
