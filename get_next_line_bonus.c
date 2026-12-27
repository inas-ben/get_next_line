/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibendris <ibendris@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:10:19 by ibendris          #+#    #+#             */
/*   Updated: 2026/11/27 19:52:37 by ibendris         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*save_rest(char *text)
{
	char	*rest;
	size_t	j;
	size_t	i;

	i = 0;
	while (text[i] && text[i] != '\n')
		i++;
	if (!text[i])
		return (free(text), NULL);
	i++;
	rest = malloc(ft_strlen(text) - i + 1);
	if (!rest)
		return (free(text), NULL);
	j = 0;
	while (text[i + j])
	{
		rest[j] = text[i + j];
		j++;
	}
	rest[j] = '\0';
	free(text);
	return (rest);
}

char	*jib_line(char *text)
{
	size_t	i;
	size_t	j;
	char	*line;

	i = 0;
	if (!text || !text[0])
		return (NULL);
	while (text[i] && text[i] != '\n')
		i++;
	if (text[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = text[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

char	*read_line(int fd, char *text)
{
	char	*buffer;
	ssize_t	bytes_read;

	if (BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (free(text), NULL);
	bytes_read = 1;
	while (bytes_read > 0 && !newline(text))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buffer);
			free(text);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		text = ft_strjoin(text, buffer);
		if (!text)
			return (free(buffer), NULL);
	}
	free(buffer);
	return (text);
}

char	*get_next_line(int fd)
{
	static char	*text[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	text[fd] = read_line(fd, text[fd]);
	if (!text[fd])
		return (NULL);
	line = jib_line(text[fd]);
	if (!line)
	{
		free(text[fd]);
		text[fd] = NULL;
		return (NULL);
	}
	text[fd] = save_rest(text[fd]);
	return (line);
}
