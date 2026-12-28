/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

t_boolean	parse_unit(const char **s, t_unit *unit)
{
	init_unit(unit);
	parse_flags(s, unit);
	parse_width(s, unit);
	if (unit->width == NUM_ERROR)
		return (FALSE);
	parse_precision(s, unit);
	if (unit->precision == NUM_ERROR)
		return (FALSE);
	parse_conversion(s, unit);
	if (unit->conversion == CONV_UNDEFINED)
		return (FALSE);
	return (TRUE);
}

t_boolean	print_unit(int *print_count, t_unit *unit, va_list *list)
{
	t_format	format;

	init_format(&format, unit, list);
	return (print(print_count, &format, unit));
}

t_boolean	handle_unit(const char **s, int *print_count, va_list *list)
{
	t_unit		unit;
	const char	*percent;

	percent = *s;
	(*s)++;
	if (!parse_unit(s, &unit))
	{
		if (**s == '\0' || unit.width == NUM_ERROR
			|| unit.precision == NUM_ERROR)
			return (FALSE);
		*s = percent;
		return (handle_literal(s, print_count));
	}
	return (print_unit(print_count, &unit, list));
}

t_boolean	handle_literal(const char **s, int *print_count)
{
	if (write(1, *s, 1) == -1)
		return (FALSE);
	(*print_count)++;
	(*s)++;
	return (TRUE);
}

int	ft_printf(const char *s, ...)
{
	int			print_count;
	t_boolean	ok;
	va_list		list;

	print_count = 0;
	va_start(list, s);
	while (*s)
	{
		if (*s == '%')
			ok = handle_unit(&s, &print_count, &list);
		else
			ok = handle_literal(&s, &print_count);
		if (!ok)
		{
			va_end(list);
			return (-1);
		}
	}
	va_end(list);
	return (print_count);
}
