/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 15:02:46 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/23 20:19:51 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <time.h>
int	main(void)
{
	int fd;
	char *line;
	fd = open("simo.txt", O_RDONLY);
	if (fd < 0)
		return (perror("open"), 1);
        line = get_next_line(fd);
	while (line)
	{
		
		printf("%s", line);
        free(line);
        line = get_next_line(fd);
	}
    
    close(fd);
}