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

int	print_sign_or_prefix(int *print_count, t_unit *unit, t_format *format)
{
	char	*sign;

	sign = get_sign(unit, format);
	if (sign != NULL)
	{
		if ((write(1, &sign[0], 1) == WRITE_ERR))
			return (WRITE_ERR);
		(*print_count)++;
	}
	return (0);
}

int	print_before_value(int *print_count, t_unit *unit, t_format *format)
{
	if (!unit->left_align)
	{
		if (pad(print_count, format->space_paading, ' ') == WRITE_ERR)
			return (WRITE_ERR);
		if (print_sign_or_prefix(print_count, unit, format) == WRITE_ERR)
			return (WRITE_ERR);
		if (pad(print_count, format->width_zeroes + format->precision_zeroes,
				'0') == WRITE_ERR)
			return (WRITE_ERR);
	}
	else
	{
		if (print_sign_or_prefix(print_count, unit, format) == WRITE_ERR)
			return (WRITE_ERR);
		if (pad(print_count, format->precision_zeroes, '0') == WRITE_ERR)
			return (WRITE_ERR);
	}
	return (0);
}

int	print(int *print_count, t_unit *unit, t_format *format)
{
	char	*val;

	if (print_before_value(print_count, unit, format) == WRITE_ERR)
		return (WRITE_ERR);
	if (unit->conversion == SINGLE_CHAR || unit->conversion == PERCENT
		|| is_numeric(unit->conversion))
		val = format->buf;
	else
		val = format->value;
	if (put_str_n(print_count, val, format->length) == WRITE_ERR)
		return (WRITE_ERR);
	if (unit->left_align)
	{
		if (pad(print_count, format->space_paading, ' ') == WRITE_ERR)
			return (WRITE_ERR);
	}
	return (0);
}
