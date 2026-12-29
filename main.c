/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 15:02:46 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/29 20:18:52 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	char *line;
	line = NULL;
	int fd;
	fd = open("simo.txt", O_RDONLY);
	if (fd < 0)
		return (-1);
	line = get_next_line(fd);

	while (line)
	{
		printf("res = %s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}