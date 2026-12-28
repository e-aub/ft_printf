/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

t_boolean	print_sign_or_prefix(int *print_count, t_format *format)
{
	size_t	prefix_len;

	prefix_len = ft_strlen(format->prefix);
	if (write(1, format->prefix, prefix_len) == -1)
		return (FALSE);
	(*print_count) = (*print_count) + prefix_len;
	return (TRUE);
}

t_boolean	print_before_value(int *print_count, t_format *format, t_unit *unit)
{
	if (!unit->left_align)
	{
		if (!pad(print_count, format->width_spaces, ' '))
			return (FALSE);
		if (!print_sign_or_prefix(print_count, format))
			return (FALSE);
		if (!pad(print_count, format->width_zeroes + format->precision_zeroes,
				'0'))
			return (FALSE);
	}
	else
	{
		if (!print_sign_or_prefix(print_count, format))
			return (FALSE);
		if (!pad(print_count, format->precision_zeroes, '0'))
			return (FALSE);
	}
	return (TRUE);
}

t_boolean	print(int *print_count, t_format *format, t_unit *unit)
{
	if (!print_before_value(print_count, format, unit))
		return (FALSE);
	if (!put_str_n(print_count, format->value, format->length))
		return (FALSE);
	if (unit->left_align)
	{
		if (!pad(print_count, format->width_spaces, ' '))
			return (FALSE);
	}
	return (TRUE);
}
