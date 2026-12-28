/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_numbers_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_atoi(const char **s)
{
	unsigned long	res;
	t_boolean		exist;

	res = 0;
	exist = FALSE;
	while (**s && (**s >= '0' && **s <= '9'))
	{
		exist = TRUE;
		if (res > (unsigned long)((INT_MAX) - (**s - 48)) / 10)
			return (NUM_ERROR);
		else
			res = (res * 10) + (**s - 48);
		(*s)++;
	}
	if (exist == FALSE)
		return (NUM_UNDEFINED);
	return (res);
}

void	ft_utoa_base(t_format *format, unsigned long n, char *digits,
		unsigned long base)
{
	if (n >= base)
		ft_utoa_base(format, n / base, digits, base);
	format->buf[format->length] = digits[n % base];
	format->length++;
}
