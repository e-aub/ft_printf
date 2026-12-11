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

t_boolean	print_unit(t_unit *unit, int *print_count, va_list *list)
{
	t_format	format;

	init_format(&format, unit, list);
	return (print(print_count, unit, &format));
}

t_boolean	handle_unit(const char **s, int *count, va_list *list)
{
	t_unit	unit;

	(*s)++;
	if (!parse_unit(s, &unit))
		return (FALSE);
	if (!print_unit(&unit, count, list))
		return (FALSE);
	return (TRUE);
}

t_boolean	handle_literal(const char **s, int *count)
{
	if (write(1, *s, 1) == -1)
		return (FALSE);
	*count += 1;
	(*s)++;
	return (TRUE);
}

int	ft_printf(const char *s, ...)
{
	int			written_count;
	t_boolean	ok;
	va_list		list;

	written_count = 0;
	va_start(list, s);
	while (*s)
	{
		if (*s == '%')
			ok = handle_unit(&s, &written_count, &list);
		else
			ok = handle_literal(&s, &written_count);
		if (!ok)
		{
			va_end(list);
			return (-1);
		}
	}
	va_end(list);
	return (written_count);
}
