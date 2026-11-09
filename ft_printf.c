#include "ft_printf.h"

//   int i = 0;
//         while (i < unit->width)
//         {
//             written = write(1, " ", 1);
//             if (written == -1)
//             {
//                 *print_count = -1;
//                 return;
//             }
//             *print_count++;
//             i++;
//         }
//     }

static void init_unit(t_unit *unit)
{
    unit->alt_form = 0;
    unit->conversion = CONV_UNDEFINED;
    unit->left_align = 0;
    unit->precision = NUM_UNDEFINED;
    unit->show_sign = 0;
    unit->space = 0;
    unit->width = NUM_UNDEFINED;
    unit->zero_pad = 0;
}

static void parse_flags(const char **s, t_unit *unit)
{
    while (**s)
    {
        if (**s == '-')
            unit->left_align = 1;
        else if (**s == '0')
            unit->zero_pad = 1;
        else if (**s == '+')
            unit->show_sign = 1;
        else if (**s == ' ')
            unit->space = 1;
        else if (**s == '#')
            unit->alt_form = 1;
        else
            return;

        if (unit->left_align == 1 || unit->zero_pad == 1 || unit->show_sign == 1 || unit->space == 1 || unit->alt_form == 1)
        {
            (*s)++;
        }
    }
}

static void parse_width(const char **s, t_unit *unit)
{
    int width = ft_atoi(s);
    unit->width = width;
}

static void parse_precision(const char **s, t_unit *unit)
{
    if (**s && **s == '.')
    {
        (*s)++;
        int precision = ft_atoi(s);
        unit->precision = precision;
    }
}

static void parse_conversion(const char **s, t_unit *unit)
{
    if (**s)
    {
        if (**s == 'c')
            unit->conversion = SINGLE_CHAR;
        else if (**s == 's')
            unit->conversion = STRING;
        else if (**s == 'p')
            unit->conversion = POINTER;
        else if (**s == 'd')
            unit->conversion = DECIMAL;
        else if (**s == 'i')
            unit->conversion = INTEGER;
        else if (**s == 'u')
            unit->conversion = UNSIGNED;
        else if (**s == 'X')
            unit->conversion = UPPER_HEXA;
        else if (**s == 'x')
            unit->conversion = LOWER_HEXA;
        else if (**s == '%')
            unit->conversion = PERCENT;
    }

    if (unit->conversion != -1)
    {
        (*s)++;
    }
}

static int validate_unit(t_unit *unit)
{
}

static int parse_unit(const char **s, t_unit *unit)
{
    init_unit(unit);
    parse_flags(s, unit);
    parse_width(s, unit);
    if (unit->width == NUM_ERROR)
    {
        return FALSE;
    }
    parse_precision(s, unit);
    if (unit->precision == NUM_ERROR)
    {
        return FALSE;
    }
    parse_conversion(s, unit);
    if (unit->conversion == CONV_UNDEFINED)
    {
        return FALSE;
    }
    return TRUE;
}

static void print_percent(int *print_count)
{
    ssize_t written;

    written = write(1, "%", 1);
    if (written == WRITE_ERR)
    {
        *print_count = WRITE_ERR;
        return;
    }
    (*print_count)++;
}

void put_str_n(int *print_count, char *s, int n)
{
    int i;
    i = 0;
    while (*s && i < n)
    {
        ssize_t written;

        written = write(1, &s[i], 1);
        if (written == WRITE_ERR)
        {
            *print_count = WRITE_ERR;
            return;
        }
        (*print_count)++;
        i++;
    }
}

void put_str(int *print_count, char *s)
{
    while (*s)
    {
        ssize_t written;

        written = write(1, s, 1);
        if (written == WRITE_ERR)
        {
            *print_count = WRITE_ERR;
            return;
        }
        (*print_count)++;
        s++;
    }
}

static void print_string(int *print_count, t_unit *unit, va_list *list)
{
    char *s;
    s = va_arg(*list, char *);
    int max;
    max = unit->precision;

    if (max != NUM_ERROR && max != NUM_UNDEFINED)
    {
        put_str_n(print_count, s, max);
    }else{
        put_str(print_count, s);
    }
}

static void print_unit(t_unit *unit, int *print_count, va_list *list)
{
    ssize_t written;
    written = 0;
    if (unit->conversion == PERCENT)
    {
        print_percent(print_count);
    }
    else if (unit->conversion == STRING)
    {
        print_string(print_count, unit, list);
    }
}

int ft_printf(const char *s, ...)
{
    int written_count;
    written_count = 0;
    va_list list;

    va_start(list, s);

    while (*s)
    {

        if (*s == '%')
        {
            t_unit unit;
            s++;
            if (!parse_unit(&s, &unit))
            {
                return -1;
            }
            print_unit(&unit, &written_count, &list);

            if (written_count == -1)
            {
                return -1;
            }
        }
        else
        {
            // printf("write: '%c'", *s);
            written_count += 1;
            write(1, s, 1);
            s++;
        }
    }
    return written_count;
}