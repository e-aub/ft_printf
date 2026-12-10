#include "ft_printf_bonus.h"

int	parse_unit(const char **s, t_unit *unit)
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

int	print_unit(t_unit *unit, int *print_count, va_list *list)
{
	t_format	format;

	init_format(&format, unit, list);
	return (print(print_count, unit, &format));
}

int	handle_unit(const char **s, int *count, va_list *list)
{
	t_unit	unit;

	(*s)++;
	if (!parse_unit(s, &unit))
		return (PARSE_ERR);
	if (print_unit(&unit, count, list) == WRITE_ERR)
		return (WRITE_ERR);
	return (0);
}

int	handle_literal(const char **s, int *count)
{
	if (write(1, *s, 1) == WRITE_ERR)
		return (WRITE_ERR);
	*count += 1;
	(*s)++;
	return (0);
}

int	ft_printf(const char *s, ...)
{
	int		written_count;
	int		status;
	va_list	list;

	written_count = 0;
	va_start(list, s);
	while (*s)
	{
		if (*s == '%')
			status = handle_unit(&s, &written_count, &list);
		else
			status = handle_literal(&s, &written_count);
		if (status == PARSE_ERR)
			return (-1);
		if (status == WRITE_ERR)
		{
			va_end(list);
			return (WRITE_ERR);
		}
	}
	va_end(list);
	return (written_count);
}
