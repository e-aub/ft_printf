/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_extract_num_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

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
	format->numeric = TRUE;
	ft_utoa_base(format, u_n, DEC_DIGITS, 10);
}

void	extract_hex(t_format *format, t_unit *unit, va_list *list)
{
	unsigned int	n;
	char			*digits;

	n = va_arg(*list, unsigned int);
	digits = HEX_LOWER;
	if (unit->conversion == UPPER_HEXA)
		digits = HEX_UPPER;
	if (n == 0)
		format->is_zero = TRUE;
	if (unit->alt_form && !format->is_zero)
	{
		if (unit->conversion == UPPER_HEXA)
			format->prefix = "0X";
		else if (unit->conversion == LOWER_HEXA)
			format->prefix = "0x";
	}
	format->numeric = TRUE;
	ft_utoa_base(format, n, digits, 16);
}

void	extract_pointer(t_format *format, va_list *list)
{
	void	*p;

	p = va_arg(*list, void *);
	if (!p)
	{
		format->value = NIL_STR;
		format->length = ft_strlen(format->value);
		return ;
	}
	format->prefix = "0x";
	format->numeric = TRUE;
	ft_utoa_base(format, (unsigned long)p, HEX_LOWER, 16);
}

void	extract_unsigned(t_format *format, va_list *list)
{
	unsigned int	n;

	n = va_arg(*list, unsigned int);
	if (n == 0)
		format->is_zero = TRUE;
	format->numeric = TRUE;
	ft_utoa_base(format, n, DEC_DIGITS, 10);
}
