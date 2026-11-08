#include "ft_printf.h"

static void init_unit(t_unit *unit)
{
    unit->alt_form = 0;
    unit->conversion = -1;
    unit->left_align = 0;
    unit->precision = -1;
    unit->show_sign = 0;
    unit->space = 0;
    unit->width = -2;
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
            *s++;
        }
    }
}

static void parse_width(const char **s, t_unit *unit)
{
        printf("parse_width");

    int width = ft_atoi(s);
    unit->width = width;
}

static void parse_precision(const char **s, t_unit *unit)
{
    if (**s && **s == '.')
    {
        printf("parse_precision");
        *s++;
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
        *s++;
    }
}

static void parse_unit(const char **s, t_unit *unit)
{
    init_unit(unit);
    printf("after init");
    while (**s)
    {
        parse_flags(s, unit);
        parse_width(s, unit);
        parse_precision(s, unit);
        parse_conversion(s, unit);
    }
}

int ft_printf(const char *s, ...)
{
    size_t written_count;

    while (*s)
    {
        if (*s == '%')
        {
            t_unit unit;
            s++;
            printf("before parse_unit");

            parse_unit(&s, &unit);
            printf("left_align: %d\nzero_pad: %d\nalt_form: %d\nshow_sign: %d\nspace: %d\nwidth: %d\nprecision: %d\nconversion: %d\n",
                   unit.left_align, unit.zero_pad, unit.alt_form, unit.show_sign, unit.space, unit.width, unit.precision, unit.conversion);
        }
        else
        {
            written_count += 1;
            write(1, s, 1);
            s++;
        }
    }
}