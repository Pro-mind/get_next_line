/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbarbaq <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 12:44:26 by sbarbaq           #+#    #+#             */
/*   Updated: 2025/11/07 12:44:28 by sbarbaq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_to_rest(int fd, char *rest)
{
	char	*buf;
	ssize_t	bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	bytes = 1;
	while (bytes > 0 && !ft_strchr_gnl(rest, '\n'))
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buf), free(rest), NULL);
		buf[bytes] = '\0';
		rest = ft_strjoin_gnl(rest, buf);
		if (!rest)
			return (free(buf), NULL);
	}
	free(buf);
	return (rest);
}

static char	*extract_line(char *rest)
{
	size_t	i;
	char	*line;

	if (!rest || !*rest)
		return (NULL);
	i = 0;
	while (rest[i] && rest[i] != '\n')
		i++;
	if (rest[i] == '\n')
		line = ft_substr_gnl(rest, 0, i + 1);
	else
		line = ft_substr_gnl(rest, 0, i);
	return (line);
}

static char	*update_rest(char *rest)
{
	size_t	i;
	char	*new_rest;

	i = 0;
	while (rest[i] && rest[i] != '\n')
		i++;
	if (!rest[i])
		return (free(rest), NULL);
	new_rest = ft_substr_gnl(rest, i + 1, ft_strlen_gnl(rest) - i - 1);
	free(rest);
	return (new_rest);
}

char	*get_next_line(int fd)
{
	static char	*rests[FD_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= FD_MAX)
		return (NULL);
	rests[fd] = read_to_rest(fd, rests[fd]);
	if (!rests[fd])
		return (NULL);
	line = extract_line(rests[fd]);
	rests[fd] = update_rest(rests[fd]);
	return (line);
}
