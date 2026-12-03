/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asidki <asidki@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 10:41:33 by asidki            #+#    #+#             */
/*   Updated: 2026/11/23 10:02:09 by asidki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*clean_and_null(char **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
	return (NULL);
}

static char	*read_until_nl(int fd, char *stash)
{
	char	*buf;
	char	*old_stash;
	ssize_t	bytes_read;

	buf = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buf)
		return (clean_and_null(&stash));
	bytes_read = read(fd, buf, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		buf[bytes_read] = '\0';
		old_stash = stash;
		stash = ft_strjoin(old_stash, buf);
		free(old_stash);
		if (!stash)
			return (clean_and_null(&buf));
		if (ft_strchr(buf, '\n'))
			break ;
		bytes_read = read(fd, buf, BUFFER_SIZE);
	}
	free(buf);
	if (bytes_read == -1)
		return (clean_and_null(&stash));
	return (stash);
}

static char	*clean_line_save_remain(char **stash)
{
	char	*clean_line;
	char	*old_stash;
	size_t	i;

	if (!*stash || !**stash)
		return (NULL);
	i = 0;
	while ((*stash)[i] && (*stash)[i] != '\n')
		i++;
	if ((*stash)[i] == '\n')
		i++;
	clean_line = ft_substr(*stash, 0, i);
	old_stash = *stash;
	if (old_stash[i] && clean_line)
		*stash = ft_substr(*stash, i, ft_strlen(*stash) - i);
	else
		*stash = NULL;
	if (!clean_line || (old_stash[i] && !*stash))
	{
		free(old_stash);
		return (clean_and_null(&clean_line));
	}
	free(old_stash);
	return (clean_line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*remain;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_until_nl(fd, stash);
	if (!stash)
		return (NULL);
	line = clean_line_save_remain(&stash);
	if (!line)
		return (clean_and_null(&stash));
	return (line);
}
