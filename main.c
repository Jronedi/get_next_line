/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:08:44 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/09 17:54:56 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>


int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

static size_t	ft_get_len(size_t s_len, unsigned int start, size_t len)
{
	size_t	sub_len;

	if (start >= s_len)
		return (0);
	sub_len = s_len - start;
	if (len > sub_len)
		return (sub_len);
	return (len);
}

char	*ft_substr(char *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	sub_len;
	char	*sub;

	if (!s)
		return (NULL);
	sub_len = ft_get_len(ft_strlen(s), start, len);
	sub = malloc(sub_len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < sub_len)
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}
int main()
{
char *str;

str = ft_substr("Hello", 7, 3);
printf("Result: [%s]\n", str);
free(str);
}