/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_extract_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	extract_string(t_format *format, t_unit *unit, va_list *list)
{
	format->value = va_arg(*list, char *);
	if (!format->value)
	{
		if (unit->precision != NUM_UNDEFINED && unit->precision < NULL_STR_LEN)
			format->value = "";
		else
			format->value = NULL_STR;
	}
	format->length = ft_strlen(format->value);
}

void	extract_char(t_format *format, va_list *list)
{
	char	c;

	c = va_arg(*list, int);
	c_cpy(c, format->buf);
	format->length = 1;
}

void	extract_value(t_format *format, t_unit *unit, va_list *list)
{
	format->value = format->buf;
	if (unit->conversion == PERCENT)
	{
		c_cpy('%', format->buf);
		format->length = 1;
	}
	else if (unit->conversion == STRING)
		extract_string(format, unit, list);
	else if (unit->conversion == SINGLE_CHAR)
		extract_char(format, list);
	else if (unit->conversion == DECIMAL)
		extract_decimal(format, unit, list);
	else if (unit->conversion == LOWER_HEXA || unit->conversion == UPPER_HEXA)
		extract_hex(format, unit, list);
	else if (unit->conversion == POINTER)
		extract_pointer(format, list);
	else if (unit->conversion == UNSIGNED)
		extract_unsigned(format, list);
}
