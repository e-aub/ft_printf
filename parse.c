#include "ft_printf.h"
void init_unit(t_unit *unit)
{
    unit->alt_form = FALSE;
    unit->conversion = CONV_UNDEFINED;
    unit->left_align = FALSE;
    unit->precision = NUM_UNDEFINED;
    unit->show_sign = FALSE;
    unit->space = FALSE;
    unit->width = NUM_UNDEFINED;
    unit->zero_pad = FALSE;
}

void parse_flags(const char **s, t_unit *unit)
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

        (*s)++;
    }
}




void parse_width(const char **s, t_unit *unit)
{
    int width = ft_atoi(s);
    unit->width = width;
}

void parse_precision(const char **s, t_unit *unit)
{
    if (**s && **s == '.')
    {
        (*s)++;
        int precision = ft_atoi(s);

        if (precision == NUM_UNDEFINED)
        {
            precision = DEFAULT;
        }
        unit->precision = precision;
    }
}

void parse_conversion(const char **s, t_unit *unit)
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

    if (unit->conversion != CONV_UNDEFINED)
    {
        (*s)++;
    }
}

int parse_unit(const char **s, t_unit *unit)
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
    // else{
    //     if(unit->conversion == UPPER_HEXA || unit->conversion == LOWER_HEXA){
    //         printf("%s\n", "HEXA!");
    //     }
    // }
    return TRUE;
}