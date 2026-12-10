#include "ft_printf_bonus.h"

enum e_boolean	is_numeric(enum e_conversion conversion)
{
	return (conversion == DECIMAL || conversion == UPPER_HEXA
		|| conversion == LOWER_HEXA);
}

void	apply_precision(t_format *format, t_unit *unit)
{
	if (unit->conversion == STRING)
		format->length = min_of(format->length, unit->precision);
	else if (is_numeric(unit->conversion))
	{
		if (unit->precision == 0 && format->buf[0] == '0')
			format->length = 0;
		if (unit->precision < format->length)
			unit->precision = format->length;
		format->precision_zeroes = max_of(0,
				unit->precision - format->length);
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
		+ format->sign_len + format->prefix_len;
	if (is_numeric(unit->conversion) && unit->zero_pad
		&& !unit->left_align && unit->precision == NUM_UNDEFINED)
		format->width_zeroes = unit->width - total;
	format->space_paading = unit->width - total - format->width_zeroes;
}

void	init_format(t_format *format, t_unit *unit, va_list *list)
{
	format->length = 0;
	format->precision_zeroes = 0;
	format->width_zeroes = 0;
	format->prefix_len = 0;
	format->print_count = 0;
	format->sign = SIGN_UNDEFINED;
	format->sign_len = 0;
	format->space_paading = 0;
	format->value = NULL;
	extract_value(format, unit, list);
	calculate(format, unit);
}
