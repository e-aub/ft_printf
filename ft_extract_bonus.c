#include "ft_printf_bonus.h"

void	extract_string(t_format *format, va_list *list)
{
	format->value = va_arg(*list, char *);
	if (!format->value)
		format->value = "(null)";
	format->length = ft_strlen(format->value);
}

void	extract_char(t_format *format, va_list *list)
{
	char	c;

	c = va_arg(*list, int);
	c_cpy(c, format->buf);
	format->length = 1;
}

void	extract_decimal(t_format *format, t_unit *unit, va_list *list)
{
	int				n;
	unsigned int	u_n;

	n = va_arg(*list, int);
	u_n = n;
	if (n < 0)
	{
		u_n = -u_n;
		format->prefix = "-";
	}
	else
	{
		if (n == 0)
			format->is_zero = TRUE;
		if (unit->show_sign)
			format->prefix = "+";
		else if (unit->space)
			format->prefix = " ";
	}
	itoatob(u_n, format->buf, &format->length);
}

void	extract_hex(t_format *format, t_unit *unit, va_list *list)
{
	unsigned int	n;

	n = va_arg(*list, unsigned int);
	if (n == 0)
	{
		format->is_zero = TRUE;
	}
	if (unit->alt_form && !format->is_zero)
	{
		if (unit->conversion == UPPER_HEXA)
		{
			format->prefix = "0X";
		}
		else if (unit->conversion == LOWER_HEXA)
		{
			format->prefix = "0x";
		}
	}
	else if (unit->conversion == POINTER)
	{
		format->prefix = "0x";
	}
	ft_to_hex(n, format->buf, &format->length, unit->conversion == UPPER_HEXA);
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
		extract_string(format, list);
	else if (unit->conversion == SINGLE_CHAR)
		extract_char(format, list);
	else if (unit->conversion == DECIMAL)
		extract_decimal(format, unit, list);
	else if (unit->conversion == LOWER_HEXA || unit->conversion == UPPER_HEXA)
		extract_hex(format, unit, list);
}
