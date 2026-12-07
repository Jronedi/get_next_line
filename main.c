/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mojarone <mojarone@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:08:44 by mojarone          #+#    #+#             */
/*   Updated: 2026/12/07 19:30:56 by mojarone         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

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
    if(c == '\0')
        return &str[i];
    return NULL;
}

int main()
{
    char str[] = "hello simo im back";
    char *res = ft_strchr(str, '\0');
    printf("res = %s\n", res);
}