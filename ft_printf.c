#include "ft_printf.h"

int max_of(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

int min_of(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

size_t ft_strlen(const char *s)
{
    size_t length;

    length = 0;
    while (*s)
    {
        s++;
        length++;
    }
    return (length);
}

static void init_unit(t_unit *unit)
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

        (*s)++;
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

        if (precision == NUM_UNDEFINED)
        {
            precision = DEFAULT;
        }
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

    if (unit->conversion != CONV_UNDEFINED)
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

void pad(int *print_count, int count, char with)
{
    int i = 0;
    ssize_t written;
    written = 0;
    while (i < count)
    {
        written = write(1, &with, 1);
        if (written == WRITE_ERR)
        {
            (*print_count) = WRITE_ERR;
            return;
        }
        (*print_count)++;
        i++;
    }
}

static void print_percent(int *print_count)
{
    ssize_t written;

    written = write(1, "%", 1);
    if (written == WRITE_ERR)
    {
        (*print_count) = WRITE_ERR;
        return;
    }
    (*print_count)++;
}

void put_str_n(int *print_count, char *s, int n)
{
    int i;
    i = 0;
    while (s[i] && i < n)
    {
        ssize_t written;

        written = write(1, &s[i], 1);
        if (written == WRITE_ERR)
        {
            (*print_count) = WRITE_ERR;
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
            (*print_count) = WRITE_ERR;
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
    if (!s)
    {
        s = "(null)";
    }

    int width;
    width = unit->width;
    unit->length = ft_strlen(s);
    int padding;
    padding = 0;
    if (unit->precision != NUM_UNDEFINED)
    {
        unit->length = min_of(unit->length, unit->precision);
        // printf(GREEN "precision: %d\n" RESET, unit->precision);
    }

    // printf(GREEN "length: %d\n" RESET, length);

    if (width > 0 && width > unit->length)
    {
        padding = width - unit->length;
    }

    if (!unit->left_align)
    {
        pad(print_count, padding, ' ');
        if ((*print_count) == WRITE_ERR)
            return;
    }

    put_str_n(print_count, s, unit->length);
    if ((*print_count) == WRITE_ERR)
        return;

    if (unit->left_align)
    {
        pad(print_count, padding, ' ');
        if ((*print_count) == WRITE_ERR)
            return;
    }
}
static void print_char(int *print_count, t_unit *unit, va_list *list)
{
    char c;
    c = va_arg(*list, int);

    int width;
    width = unit->width;
    unit->length = 1;
    int padding;
    padding = 0;

    if (width > 0 && width > unit->length)
    {
        padding = width - unit->length;
    }

    if (!unit->left_align)
    {
        pad(print_count, padding, ' ');
        if ((*print_count) == WRITE_ERR)
            return;
    }

    char *s = &c;
    if ((write(1, s, 1) == WRITE_ERR))
    {
        (*print_count) = WRITE_ERR;
        return;
    }
    (*print_count)++;

    if (unit->left_align)
    {
        pad(print_count, padding, ' ');
        if ((*print_count) == WRITE_ERR)
            return;
    }
}

static void print_int(int *print_count, t_unit *unit, va_list *list)
{
    int n;
    enum Sign sign = POSITIVE;
    
    int zero_padding = 0;
    int space_padding = 0;


    n = va_arg(*list, int);
    unsigned int u_n = n;

    if (n < 0)
    {
        u_n = -n;
        sign = NEGATIVE;
    }

    unit->length = int_len(n);

    if (unit->show_sign && sign == POSITIVE)
    {
        unit->length++;
    }

    if (unit->precision == NUM_UNDEFINED)
    {
        
        if (unit->width > unit->length)
        {
            if(unit->zero_pad && !unit->left_align){
                zero_padding = unit->width - unit->length;
            }else{
                space_padding = unit->width - unit->length;
            }
        }
    }
    else
    {
        if(unit->width >= unit->precision){
            if(unit->precision == 0){
                if(n == 0){
                    unit->length = 0;
                }else{
                    unit->precision = unit->length;
                }
            }
            space_padding = unit->width - unit->precision;
            // TO CHECK
            zero_padding = unit->precision - unit->length;
            // printf("length: %d\npadding: %d\nprecision: %d\nzero_padding: %d\n", length, unit->precision, unit->width, zero_padding);
            // printf("here: %d\n", unit->precision);

        }else{
            if(unit->precision > unit->length){
                zero_padding = unit->precision - unit->length;
            }else{
                unit->length = unit->precision;
            }
        }
    }

    if (!unit->left_align)
    {
        pad(print_count, space_padding, ' ');
        if ((*print_count) == WRITE_ERR)
            return;
        
        pad(print_count, zero_padding, '0');
        if ((*print_count) == WRITE_ERR)
            return;
    }
    
    put_nbr(print_count, u_n, sign, unit);

    if (unit->left_align)
    {
        pad(print_count, space_padding, ' ');
        if ((*print_count) == WRITE_ERR)
            return;
    }
}

static void print_unit(t_unit *unit, int *print_count, va_list *list)
{
    if (unit->conversion == PERCENT)
    {
        print_percent(print_count);
    }
    else if (unit->conversion == STRING)
    {
        print_string(print_count, unit, list);
    }
    else if (unit->conversion == SINGLE_CHAR)
    {
        print_char(print_count, unit, list);
    }
    else if (unit->conversion == DECIMAL)
    {
        print_int(print_count, unit, list);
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

            if (written_count == WRITE_ERR)
            {
                va_end(list);
                return WRITE_ERR;
            }
        }
        else
        {
            if (write(1, s, 1) == WRITE_ERR)
            {
                va_end(list);
                return WRITE_ERR;
            }
            written_count += 1;
            s++;
        }
    }
    va_end(list);
    return written_count;
}