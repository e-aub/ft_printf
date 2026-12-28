/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_format_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	apply_precision(t_format *format, t_unit *unit)
{
	if (unit->conversion == STRING)
		format->length = min_of(format->length, unit->precision);
	else if (format->numeric)
	{
		if (unit->precision == 0 && format->is_zero)
			format->length = 0;
		format->precision_zeroes = max_of(0, unit->precision - format->length);
	}
}

void	calculate(t_format *format, t_unit *unit)
{
	int	total;

	if (unit->conversion == PERCENT)
		return ;
	if (unit->precision != NUM_UNDEFINED)
		apply_precision(format, unit);
	total = format->length + format->precision_zeroes
		+ ft_strlen(format->prefix);
	if (format->numeric && unit->zero_pad && !unit->left_align
		&& unit->precision == NUM_UNDEFINED)
		format->width_zeroes = unit->width - total;
	format->width_spaces = unit->width - total - format->width_zeroes;
}

void	init_format(t_format *format, t_unit *unit, va_list *list)
{
	format->length = 0;
	format->precision_zeroes = 0;
	format->width_zeroes = 0;
	format->width_spaces = 0;
	format->is_zero = FALSE;
	format->numeric = FALSE;
	format->value = NULL;
	format->prefix = "";
	extract_value(format, unit, list);
	calculate(format, unit);
}
