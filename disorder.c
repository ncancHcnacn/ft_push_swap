/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 02:09:13 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/05 19:07:22 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/ps.h"

int	compute_disorder(int *mat) //SWITCH EN LST
{
	int	mistakes;
	int	total_pairs;
	int	i;
	int	j;
	int	size;

	mistakes = 0;
	total_pairs = 0;
	i = 1;
	size = mat[0];
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			total_pairs++;
			if (mat[i] > mat[j])
				mistakes++;
			j++;
		}
		i++;
	}
	if (total_pairs == 0)
		return (0);
	return ((mistakes * 100) / total_pairs);
}

/*
#include <stdio.h>
int	main(void)
{
	int	mat[11] = {10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11};
	printf("\nmat_disorder = %d\n", get_disorder(mat));
}
*/
