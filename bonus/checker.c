/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:08:52 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 20:02:14 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/checker.h"
#include "utils/gnl_utils/gnl.h"


char	*input_reader(void)
{
	int	x;
	char	*buffer;
	char	*input;

	x = 1;
	input = NULL;
	while (x > 0)
	{
		buffer = malloc(sizeof(char) + 1);
		if (!buffer)
			return (NULL);
		x = read(0, buffer, 1);
		if (x == -1)
			return (NULL);
		buffer[1] = '\0';
		input = m_strjoin(input, buffer);
	}
	return (input);
}

int	main(int ac, char **av)
{
	t_list	*stacka;
	t_list	*stackb;
	char	*input;

	if (ac == 1)
		return (0);
	stackb = NULL;
	stacka = get_data(av);
	input = input_reader();

	m_printf(STDOUT, "\n\nINPUT = %s\n", input);
	return (0);
}
