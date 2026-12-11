/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 21:23:46 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/11 16:08:04 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*find_next_line(int fd, char *stash);
static char	*get_line(char *stash, int *next_line_start);
static char	*get_rest(char *stash, int next_line_start);
static void	*free_buffer(void *buffer);

static char	*find_next_line(int fd, char *stash)
{
	char	*buffer;
	char	*joined;
	ssize_t	bytes_read;

	if (!stash)
		stash = ft_calloc(1, sizeof(char));
	if (!stash)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free_buffer(stash));
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(stash, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free_buffer(free_buffer(buffer)));
		if (bytes_read > 0)
		{
			buffer[bytes_read] = '\0';
			joined = ft_strjoin(stash, buffer);
			free(stash);
			stash = joined;
			if (!stash)
				return (free_buffer(buffer));
		}
	}
	free(buffer);
	return (stash);
}

static char	*get_line(char *stash, int *next_line_start)
{
	int	i;

	if (!stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	*next_line_start = i;
	return (ft_substr(stash, 0, i));
}

static char	*get_rest(char *stash, int next_line_start)
{
	char	*rest;
	int		len;

	len = ft_strlen(stash) - next_line_start;
	if (len <= 0)
		return (free_buffer(stash));
	rest = ft_substr(stash, next_line_start, len);
	free(stash);
	return (rest);
}

static void	*free_buffer(void *buffer)
{
	if (buffer)
		free(buffer);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			start;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = find_next_line(fd, stash);
	if (!stash)
		return (NULL);
	start = 0;
	line = get_line(stash, &start);
	if (!line)
		stash = free_buffer(stash);
	else
		stash = get_rest(stash, start);
	return (line);
}