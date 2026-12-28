/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouel-h <ayouel-h@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 00:15:19 by ayouel-h          #+#    #+#             */
/*   Updated: 2026/12/28 00:15:19 by ayouel-h         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <limits.h>
# include <stdarg.h>
# include <unistd.h>

# define BUF_SIZE 16
# define DEC_DIGITS "0123456789"
# define HEX_LOWER "0123456789abcdef"
# define HEX_UPPER "0123456789ABCDEF"
# define NULL_STR "(null)"
# define NULL_STR_LEN 6
# define NIL_STR "(nil)"

typedef enum e_conversion
{
	CONV_UNDEFINED,
	SINGLE_CHAR,
	STRING,
	POINTER,
	DECIMAL,
	UNSIGNED,
	UPPER_HEXA,
	LOWER_HEXA,
	PERCENT
}					t_conversion;

typedef enum e_num_state
{
	NUM_UNDEFINED = -2,
	NUM_ERROR = -1,
	DEFAULT = 0
}					t_num_state;

typedef enum e_boolean
{
	TRUE = 1,
	FALSE = 0
}					t_boolean;

typedef struct s_unit
{
	t_boolean		left_align;
	t_boolean		zero_pad;
	t_boolean		alt_form;
	t_boolean		show_sign;
	t_boolean		space;
	int				width;
	int				precision;
	t_conversion	conversion;
}					t_unit;

typedef struct s_format
{
	int				length;
	int				precision_zeroes;
	char			*prefix;
	int				width_zeroes;
	int				width_spaces;
	char			*value;
	char			buf[BUF_SIZE];
	t_boolean		is_zero;
	t_boolean		numeric;
}					t_format;

int					ft_printf(const char *s, ...);
t_boolean			handle_unit(const char **s, int *print_count,
						va_list *list);
t_boolean			handle_literal(const char **s, int *print_count);
t_boolean			parse_unit(const char **s, t_unit *unit);
t_boolean			print_unit(int *print_count, t_unit *unit, va_list *list);

void				init_unit(t_unit *unit);
void				parse_flags(const char **s, t_unit *unit);
void				parse_width(const char **s, t_unit *unit);
void				parse_precision(const char **s, t_unit *unit);
void				parse_conversion(const char **s, t_unit *unit);

void				extract_value(t_format *format, t_unit *unit,
						va_list *list);
void				extract_string(t_format *format, t_unit *unit,
						va_list *list);
void				extract_char(t_format *format, va_list *list);
void				extract_decimal(t_format *format, t_unit *unit,
						va_list *list);
void				extract_hex(t_format *format, t_unit *unit, va_list *list);
void				extract_pointer(t_format *format, va_list *list);
void				extract_unsigned(t_format *format, va_list *list);

void				init_format(t_format *format, t_unit *unit, va_list *list);
void				calculate(t_format *format, t_unit *unit);
void				apply_precision(t_format *format, t_unit *unit);

t_boolean			print_sign_or_prefix(int *print_count, t_format *format);
t_boolean			print_before_value(int *print_count, t_format *format,
						t_unit *unit);
t_boolean			print(int *print_count, t_format *format, t_unit *unit);

t_boolean			pad(int *print_count, int n, char with);
t_boolean			put_str_n(int *print_count, char *s, int length);

int					ft_atoi(const char **s);
void				ft_utoa_base(t_format *format, unsigned long n,
						char *digits, unsigned long base);

void				c_cpy(char c, char *s);
int					max_of(int a, int b);
int					min_of(int a, int b);
size_t				ft_strlen(const char *s);

#endif
