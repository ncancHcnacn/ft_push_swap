/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_printf.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 23:01:18 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/08 23:01:19 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef M_PRINTF_H
# define M_PRINTF_H

//INCLUDES
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>

//PRINTF PROTOTYPE
int	m_printf(int fd, const char *format, ...);
//PRINT FUNCTIONS
int	m_putchar(const char c, int fd);
int	m_putstr(const char *str, int fd);
int	m_putnbr(long long x, int fd);
int	m_putunnbr(unsigned int x, int fd);
int	m_puthexa(const char format, unsigned long x, int fd);
int	m_putadr(void *ptr, int fd);
int	m_putchar(const char c, int fd);
int	m_putfloat(int x, int fd);

#endif
