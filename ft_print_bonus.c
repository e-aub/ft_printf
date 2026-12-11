#include "ft_printf_bonus.h"

char	*get_sign(t_unit *unit, t_format *format)
{
	if (!is_numeric(unit->conversion))
		return (NULL);
	if (unit->show_sign)
	{
		if (format->sign == POSITIVE)
			return ("+");
		else if (format->sign == NEGATIVE)
			return ("-");
	}
	else if (format->sign == NEGATIVE)
		return ("-");
	else if (format->sign == POSITIVE && unit->space)
		return (" ");
	return (NULL);
}

t_boolean	print_sign_or_prefix(int *print_count, t_unit *unit,
		t_format *format)
{
	char	*sign;

	sign = get_sign(unit, format);
	if (sign != NULL)
	{
		if (write(1, &sign[0], 1) == -1)
			return (FALSE);
		(*print_count)++;
	}
	return (TRUE);
}

t_boolean	print_before_value(int *print_count, t_unit *unit, t_format *format)
{
	if (!unit->left_align)
	{
		if (!pad(print_count, format->space_paading, ' '))
			return (FALSE);
		if (!print_sign_or_prefix(print_count, unit, format))
			return (FALSE);
		if (!pad(print_count, format->width_zeroes + format->precision_zeroes,
				'0'))
			return (FALSE);
	}
	else
	{
		if (!print_sign_or_prefix(print_count, unit, format))
			return (FALSE);
		if (!pad(print_count, format->precision_zeroes, '0'))
			return (FALSE);
	}
	return (TRUE);
}

t_boolean	print(int *print_count, t_unit *unit, t_format *format)
{
	char	*val;

	if (!print_before_value(print_count, unit, format))
		return (FALSE);
	if (unit->conversion == SINGLE_CHAR || unit->conversion == PERCENT
		|| is_numeric(unit->conversion))
		val = format->buf;
	else
		val = format->value;
	if (!put_str_n(print_count, val, format->length))
		return (FALSE);
	if (unit->left_align)
	{
		if (!pad(print_count, format->space_paading, ' '))
			return (FALSE);
	}
	return (TRUE);
}
