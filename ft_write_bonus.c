/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_write_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

t_boolean	pad(int *print_count, int n, char with)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (write(1, &with, 1) == -1)
			return (FALSE);
		(*print_count)++;
		i++;
	}
	return (TRUE);
}

t_boolean	put_str_n(int *print_count, char *s, int length)
{
	int	i;

	i = 0;
	while (i < length)
	{
		if (write(1, &s[i], 1) == -1)
			return (FALSE);
		(*print_count)++;
		i++;
	}
	return (TRUE);
}
