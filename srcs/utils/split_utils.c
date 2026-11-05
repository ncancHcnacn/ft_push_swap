/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   base_split.c                                       :+:      :+:    :+:   */
/*                                                   +:+ +:+         +:+      */
/*   By: Sugar <sganbaat@student.42lehavre.fr>     #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/09/14 23:59:38 by Sugar            #+#    #+#              */
/*   Updated: 2026/09/17 13:53:16 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/bsq.h"

int	is_sep(char c, char *charset)
{
	int	i;

	i = 0;
	while (charset[i] != '\0')
	{
		if (c == charset[i])
			return (1);
		i++;
	}
	return (0);
}

int	count_words(char *str, char *charset)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		while (str[i] && (is_sep(str[i], charset)))
			i++;
		if (str[i] && (!(is_sep(str[i], charset))))
			count++;
		while (str[i] && (!(is_sep(str[i], charset))))
			i++;
	}
	return (count);
}

char	*get_word(char *str, char *charset)
{
	int		len;
	int		i;
	char	*word;

	len = 0;
	while (str[len] && (!is_sep(str[len], charset)))
		len++;
	word = malloc((len * sizeof(char)) + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = str[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

char	**tab_creator_split(char *str, char *charset)
{
	int		tab_size;
	char	**tab;

	tab_size = count_words(str, charset);
	tab = malloc((tab_size + 1) * sizeof(char *));
	if (!tab)
		return (NULL);
	return (tab);
}

char	**ft_split(char *str, char *charset)
{
	int		i;
	char	**tab;

	tab = tab_creator_split(str, charset);
	i = 0;
	while (*str)
	{
		while (*str && is_sep(*str, charset))
		{
			str++;
		}
		if (*str)
		{
			tab[i] = get_word(str, charset);
			if (!tab)
				return (NULL);
			while (*str && (!is_sep(*str, charset)))
				str++;
			i++;
		}
	}
	tab[i] = NULL;
	return (tab);
}
