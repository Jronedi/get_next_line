/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:44:26 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/19 18:51:20 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*free_buff(char *buffer, char *buffer1)
{
	if (buffer)
		free(buffer);
	if (buffer1)
		free(buffer1);
	return (NULL);
}

static char	*find_next_line(int fd, char *stash, char *buffer)
{
	char	*joined;
	ssize_t	byte;

	if (!stash || !buffer)
		return (free_buff(stash, buffer));
	byte = 1;
	while (byte > 0 && !ft_strchr(stash, '\n'))
	{
		byte = read(fd, buffer, BUFFER_SIZE);
		if (byte < 0)
			return (free_buff(stash, buffer));
		if (byte == 0)
			break ;
		buffer[byte] = '\0';
		joined = ft_strjoin(stash, buffer);
		free(stash);
		stash = joined;
	}
	free(buffer);
	return (stash);
}

static char	*get_line(char *stash, int *next_line)
{
	int	i;

	if (!stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	*next_line = i;
	return (ft_substr(stash, 0, i));
}

static char	*get_rest(char *stash, int next_line)
{
	int	i;
	int	len;

	len = ft_strlen(stash) - next_line;
	if (len <= 0)
		return (free_buff(stash, NULL));
	i = 0;
	while (i < len)
	{
		stash[i] = stash[next_line + i];
		i++;
	}
	stash[i] = '\0';
	return (stash);
}

char	*get_next_line(int fd)
{
	static char *stash;
	char *buffer;
	char *line;
	int start;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);

	if (!stash)
		stash = ft_calloc(1, sizeof(char));
	if (!stash)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (NULL);
	stash = find_next_line(fd, stash, buffer);
	if (!stash)
		return (NULL);
	line = get_line(stash, &start);
	if (!line)
	{
		free(stash);
		return (NULL);
	}
	stash = get_rest(stash, start);
	return (line);
}