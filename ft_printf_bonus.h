#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <limits.h>
# include <stdarg.h>
# include <unistd.h>

# define BUF_SIZE 17

typedef enum e_conversion
{
	CONV_UNDEFINED,
	SINGLE_CHAR,
	STRING,
	POINTER,
	DECIMAL,
	INTEGER,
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

typedef enum e_sign
{
	POSITIVE = 1,
	NEGATIVE = -1,
	SIGN_UNDEFINED = 0
}					t_sign;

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
	int				print_count;
	int				length;
	int				precision_zeroes;
	int				sign_len;
	t_sign			sign;
	int				prefix_len;
	int				width_zeroes;
	int				space_paading;
	char			*value;
	char			buf[BUF_SIZE];
}					t_format;

int					ft_printf(const char *s, ...);
t_boolean			handle_unit(const char **s, int *count, va_list *list);
t_boolean			handle_literal(const char **s, int *count);
t_boolean			parse_unit(const char **s, t_unit *unit);
t_boolean			print_unit(t_unit *unit, int *print_count, va_list *list);

void				init_unit(t_unit *unit);
void				parse_flags(const char **s, t_unit *unit);
void				parse_width(const char **s, t_unit *unit);
void				parse_precision(const char **s, t_unit *unit);
void				parse_conversion(const char **s, t_unit *unit);

void				extract_value(t_format *format, t_unit *unit,
						va_list *list);
void				extract_string(t_format *format, va_list *list);
void				extract_char(t_format *format, va_list *list);
void				extract_decimal(t_format *format, t_unit *unit,
						va_list *list);
void				extract_hex(t_format *format, t_unit *unit, va_list *list);

t_boolean			is_numeric(t_conversion conversion);
void				init_format(t_format *format, t_unit *unit, va_list *list);
void				calculate(t_format *format, t_unit *unit);
void				apply_precision(t_format *format, t_unit *unit);

char				*get_sign(t_unit *unit, t_format *format);
t_boolean			print_sign_or_prefix(int *print_count, t_unit *unit,
						t_format *format);
t_boolean			print_before_value(int *print_count, t_unit *unit,
						t_format *format);
t_boolean			print(int *print_count, t_unit *unit, t_format *format);

t_boolean			pad(int *print_count, int count, char with);
t_boolean			put_str_n(int *print_count, char *s, int length);

int					ft_atoi(const char **s);
void				itoatob(unsigned int u_n, char *dest, int *i);
void				ft_to_hex(unsigned int n, char *buf, int *i,
						t_boolean upper);

void				c_cpy(char c, char *s);
int					max_of(int a, int b);
int					min_of(int a, int b);
size_t				ft_strlen(const char *s);

#endif
