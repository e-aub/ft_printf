/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	c_cpy(char c, char *s)
{
	if (!s)
		return ;
	s[0] = c;
	s[1] = '\0';
}

int	max_of(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

int	min_of(int a, int b)
{
	if (a < b)
		return (a);
	return (b);
}

size_t	ft_strlen(const char *s)
{
	size_t	length;

	length = 0;
	while (*s)
	{
		s++;
		length++;
	}
	return (length);
}
