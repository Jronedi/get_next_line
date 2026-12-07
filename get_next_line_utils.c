/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:34:55 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/07 21:01:24 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int ft_strlen(char *str)
{
    int i;

    i = 0;
    if (!str)
        return 0;
    while (str[i])
        i++;
    return (i);
}

char *ft_strchr(char *str, int c)
{
    int i;
    i = 0;
    if (!str)
        return NULL;
    while (str[i])
    {
        if (str[i] == c)
            return (char *)&str[i];

        i++;
    }
    if (c == '\0')
        return &str[i];
    return NULL;
}

char *ft_strdup(char *src)
{
    size_t i;

    char *dup;
    if (!src)
        return NULL;
    dup = malloc((ft_strlen(src) + 1) * sizeof(char));
    if (!dup)
        return NULL;

    i = 0;
    while (src[i])
    {
        dup[i] = src[i];
        i++;
    }
    dup[i] = '\0';
    return dup;
}

char *ft_strjoin(char *s1, char *s2)
{
    size_t i;
    size_t j;
    char *res;

    if (!s1 || !s2)
        return NULL;
    res = malloc((ft_strlen(s1) + ft_strlen(s2) + 1) * sizeof(char));
    if (!res)
        return NULL;
    i = 0;
    while (s1[i])
    {
        res[i] = s1[i];
        i++;
    }
    j = 0;
    while (s2[j])
    {
        res[i + j] = s2[j];
        j++;
    }

    res[j + i] = '\0';

    return res;
}