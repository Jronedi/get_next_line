/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 21:23:46 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/19 19:05:15 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*find_next_line(int fd, char *stash, char *buffer);
static char	*get_line(char *stash, int *next_line_start);
static char	*get_rest(char *stash, int next_line_start);
static void	*free_buffer(void *buffer, void *buffer2);

static char	*find_next_line(int fd, char *stash, char *buffer)
{
	char	*joined;
	ssize_t	bytes_read;

	if (!buffer)
		return (free_buffer(stash, NULL));
	bytes_read = 1;
	while (bytes_read > 0 && !ft_strchr(stash, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free_buffer(buffer, stash));
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		joined = ft_strjoin(stash, buffer);
		if (!joined)
			return (free_buffer(stash, buffer));
		free(stash);
		stash = joined;
	}
	free(buffer);
	return (stash);
}

static char	*get_line(char *stash, int *next_line_start)
{
	int		i;
	char	*res;

	if (!stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	*next_line_start = i;
	res = ft_substr(stash, 0, i);
	if (!res)
		return (NULL);
	return (res);
}

static char	*get_rest(char *stash, int next_line_start)
{
	int	len;
	int	i;

	len = ft_strlen(stash) - next_line_start;
	if (len <= 0)
		return (free_buffer(stash, NULL));
	i = 0;
	while (i < len)
	{
		stash[i] = stash[next_line_start + i];
		i++;
	}
	stash[i] = '\0';
	return (stash);
}

static void	*free_buffer(void *buffer, void *buffer2)
{
	if (buffer)
		free(buffer);
	if (buffer2)
		free(buffer2);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*buffer;
	int			start;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash)
		stash = ft_calloc(1, sizeof(char));
	if (!stash)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	stash = find_next_line(fd, stash, buffer);
	if (!stash)
		return (NULL);
	line = get_line(stash, &start);
	if (!line)
	{
		stash = free_buffer(stash, NULL);
		return (NULL);
	}
	stash = get_rest(stash, start);
	return (line);
}
