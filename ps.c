/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ps.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:30:06 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/04 20:12:16 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ps.h"


int	main(int ac, char **av)
{
	if (ac == 1)
		return (NULL);
	if (!m_strcmp(av[1] == "--bench"))
	{
		if (flag_checker(av[2]))
		{

		}
		//BENCh exe
		//strcmp av2
		//algo
		//return
	}
	if (flag_checker(av[1]))
	{
		//TAKE THE ALGORITHM
	}
	else
	{
		// ADAPTATIVE
	}
	//PARSE LE NB D'INT QUE L'ON DONNE
	//
	//SI LE DERNIER AV == "--BENCH"
	//	- computer disorder
	//	- the name of stategy
	//	- the total number of operations
	//	- the count of each operation
	//
	//IF ERROR, PRINT "Error\n"
	//	- arguments that are not int
	//	- intergers outside the valid range
	//	- duplicate values
	//	- ...
	// ON RECUPERE LES NB
	// ON EN FAIT UN TABLEAU DE INT
	// ON CALCULE LE DESORDRE ET LA TAILLE
	// ON REGARDE SI IL Y A UN FLAG
	// ON ORIENTE VERS UNE STRATEGIE DE TRI
	// - soit en liste chaine, soit en tableau de int
}
