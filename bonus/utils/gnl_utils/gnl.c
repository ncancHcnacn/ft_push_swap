/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gnl.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 18:10:18 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/09 20:39:48 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gnl.h"
#include "../../../includes/checker.h"

char	*m_file_reader(int fd, char *file)
{
	char	*buffer;
	int		x;

	x = 1;
	while (!m_strchr(file, '\n') && x > 0)
	{
		buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
		if (!buffer)
			return (free(file), NULL);
		x = read(fd, buffer, BUFFER_SIZE);
		if (x == -1)
			return (free(buffer), free(file), NULL);
		buffer[x] = '\0';
		file = m_strjoin(file, buffer);
		if (!file)
			return (NULL);
	}
	return (file);
}

char	*m_line_getter(const char *file)
{
	char	*next_line;
	int		len;
	int		i;

	len = 0;
	if (!file)
		return (NULL);
	while (file[len] && file[len] != '\n')
		len++;
	if (file[len] == '\n')
		len++;
	if (len == 0)
		return (NULL);
	next_line = malloc((len + 1) * sizeof(char));
	if (!next_line)
		return (NULL);
	next_line[len] = '\0';
	i = -1;
	while (file[++i] && i < len)
		next_line[i] = file[i];
	return (next_line);
}

char	*m_file_updater(const char *file)
{
	char	*updated_file;
	int		i;
	int		j;

	i = 0;
	while (file[i] && file[i] != '\n')
		i++;
	if (file[i] == '\0')
		return (free((char *)file), NULL);
	i++;
	updated_file = malloc((m_strlen(file + i) + 1) * sizeof(char));
	if (!updated_file)
		return (free((char *)file), free(updated_file), NULL);
	j = 0;
	while (file[i])
		updated_file[j++] = file[i++];
	updated_file[j] = '\0';
	return (free((char *)file), updated_file);
}

char	*get_next_line(int fd)
{
	static char	*file[FD_MAX];
	char		*next_line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE < 1)
		return (NULL);
	file[fd] = m_file_reader(fd, file[fd]);
	if (!file[fd])
		return (NULL);
	next_line = m_line_getter(file[fd]);
	file[fd] = m_file_updater(file[fd]);
	return (next_line);
}
/*
#include <stdio.h>
int	main(void)
{
	int	fd1 = open("tests_files/1.txt", O_RDONLY);
	char	*line = get_next_line(fd1);

	printf("%s", line);
	free(line);
	while (line != NULL)
	{
		line = get_next_line(fd1);
		printf("%s", line);
		free(line);
	}
	return (0);
}
*/
