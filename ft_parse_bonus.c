/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	init_unit(t_unit *unit)
{
	unit->alt_form = FALSE;
	unit->conversion = CONV_UNDEFINED;
	unit->left_align = FALSE;
	unit->precision = NUM_UNDEFINED;
	unit->show_sign = FALSE;
	unit->space = FALSE;
	unit->width = NUM_UNDEFINED;
	unit->zero_pad = FALSE;
}

void	parse_flags(const char **s, t_unit *unit)
{
	while (**s)
	{
		if (**s == '-')
			unit->left_align = TRUE;
		else if (**s == '0')
			unit->zero_pad = TRUE;
		else if (**s == '+')
			unit->show_sign = TRUE;
		else if (**s == ' ')
			unit->space = TRUE;
		else if (**s == '#')
			unit->alt_form = TRUE;
		else
			return ;
		(*s)++;
	}
}

void	parse_width(const char **s, t_unit *unit)
{
	int	width;

	width = ft_atoi(s);
	if (width == NUM_UNDEFINED)
		width = 0;
	unit->width = width;
}

void	parse_precision(const char **s, t_unit *unit)
{
	int	precision;

	if (**s && **s == '.')
	{
		(*s)++;
		precision = ft_atoi(s);
		if (precision == NUM_UNDEFINED)
			precision = DEFAULT;
		unit->precision = precision;
	}
}

void	parse_conversion(const char **s, t_unit *unit)
{
	if (**s == 'c')
		unit->conversion = SINGLE_CHAR;
	else if (**s == 's')
		unit->conversion = STRING;
	else if (**s == 'p')
		unit->conversion = POINTER;
	else if (**s == 'd' || **s == 'i')
		unit->conversion = DECIMAL;
	else if (**s == 'u')
		unit->conversion = UNSIGNED;
	else if (**s == 'X')
		unit->conversion = UPPER_HEXA;
	else if (**s == 'x')
		unit->conversion = LOWER_HEXA;
	else if (**s == '%')
		unit->conversion = PERCENT;
	if (unit->conversion != CONV_UNDEFINED)
		(*s)++;
}
