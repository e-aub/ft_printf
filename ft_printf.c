#include "ft_printf.h"
#include <string.h>

void c_cpy(char c, char *s)
{
    if (!s)
    {
        return;
    }

    s[0] = c;
    s[1] = '\0';
}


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

enum BOOLEAN is_numeric(enum Conversion conversion)
{
    return conversion == DECIMAL;
}

void extract_value(t_format *format, t_unit *unit, va_list *list)
{
    if (unit->conversion == PERCENT)
    {
        c_cpy('%', format->buf);
        format->length = 1;
    }
    else if (unit->conversion == STRING)
    {
        format->value = va_arg(*list, char *);
        if (!format->value)
        {
            format->value = "(null)";
        }

        format->length = ft_strlen(format->value);
    }
    else if (unit->conversion == SINGLE_CHAR)
    {
        char c;
        c = va_arg(*list, int);
        c_cpy(c, format->buf);
        format->length = 1;
    }
    else if (unit->conversion == DECIMAL)
    {
        int n;
        n = va_arg(*list, int);
        unsigned int u_n = n;
        format->sign = POSITIVE;
       
        if (n < 0)
        {
            u_n = -n;
            format->sign_len = 1;
            format->sign = NEGATIVE;
        }
        if(unit->show_sign || unit->space){
            format->sign_len = 1;
        }
        itoatob(u_n, format->buf, &format->length);
    }
}

void calculate(t_format *format, t_unit *unit)
{
    if(unit->conversion == PERCENT){
        return;
    }
    if (unit->precision != NUM_UNDEFINED)
    {
        if (unit->conversion == STRING)
            format->length = min_of(format->length, unit->precision);
        else if (is_numeric(unit->conversion))
        {   
            if (unit->precision == 0 && strncmp(format->buf, "0", 1) == 0)
                format->length = 0;

            if (unit->precision < format->length)
                unit->precision = format->length;

            format->precision_zeroes = max_of(0, unit->precision - format->length);
        }
    }

    int total = format->length + format->precision_zeroes + format->sign_len + format->prefix_len;

    if (is_numeric(unit->conversion) && unit->zero_pad && !unit->left_align && unit->precision == NUM_UNDEFINED)
        format->width_zeroes = unit->width - total;

    format->space_paading = unit->width - total - format->width_zeroes;
}
void init_format(t_format *format, t_unit *unit, va_list *list)
{
    format->length = 0;
    format->precision_zeroes = 0;
    format->width_zeroes = 0;
    format->prefix_len = 0;
    format->print_count = 0;
    format->sign = SIGN_UNDEFINED;
    format->sign_len = 0;
    format->space_paading = 0;
    format->value = NULL;

    extract_value(format, unit, list);
    calculate(format, unit);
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

// static int validate_unit(t_unit *unit)
// {
// }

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

int pad(int *print_count, int count, char with)
{
    int i = 0;
    if (count <= 0)
    {
        return 0;
    }

    while (i < count)
    {
        if (write(1, &with, 1) == WRITE_ERR)
        {
            return -1;
        }
        (*print_count)++;
        i++;
    }
    return 0;
}

void print_percent(int *print_count)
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

// static void print_string(int *print_count, t_unit *unit, va_list *list)
// {
//     char *s;
//     s = va_arg(*list, char *);
//     if (!s)
//     {
//         s = "(null)";
//     }

//     int width;
//     int length;
//     width = unit->width;
//     length = ft_strlen(s);
//     int padding;
//     padding = 0;
//     if (unit->precision != NUM_UNDEFINED)
//     {
//         length = min_of(length, unit->precision);
//         // printf(GREEN "precision: %d\n" RESET, unit->precision);
//     }

//     // printf(GREEN "length: %d\n" RESET, length);

//     if (width > 0 && width > length)
//     {
//         padding = width - length;
//     }

//     if (!unit->left_align)
//     {
//         pad(print_count, padding, ' ');
//         if ((*print_count) == WRITE_ERR)
//             return;
//     }

//     put_str_n(print_count, s, length);
//     if ((*print_count) == WRITE_ERR)
//         return;

//     if (unit->left_align)
//     {
//         pad(print_count, padding, ' ');
//         if ((*print_count) == WRITE_ERR)
//             return;
//     }
// }

int print_sign_and_prefix(int *print_count, t_unit *unit, t_format *format){
    char *sign = NULL;
    if(is_numeric(unit->conversion)){
        if(unit->show_sign){
            if(format->sign == POSITIVE){
                sign = "+";
            }else if(format->sign == NEGATIVE){
                sign = "-";
            }
        }else if(format->sign == NEGATIVE){
            sign = "-";
        }else if(format->sign == POSITIVE && unit->space){
            sign = " ";
        }
    }

    if(sign != NULL){
        if ((write(1, &sign[0], 1) == WRITE_ERR))
            return WRITE_ERR;
        (*print_count)++;
    }
    return 0;
}


int print(int *print_count, t_unit *unit, t_format *format)
{
    int i;
    if (!unit->left_align)
    {
        if (pad(print_count, format->space_paading, ' ') == WRITE_ERR)
            return WRITE_ERR;
        if (print_sign_and_prefix(print_count, unit, format) == WRITE_ERR)
            return WRITE_ERR;
        if (pad(print_count, format->width_zeroes + format->precision_zeroes, '0') == WRITE_ERR)
            return WRITE_ERR;
    }else{
        if (print_sign_and_prefix(print_count, unit, format) == WRITE_ERR)
            return WRITE_ERR;
        if (pad(print_count, format->precision_zeroes, '0') == WRITE_ERR)
            return WRITE_ERR;
    }

    
    
    i = 0;

    char *val = NULL;
    
    if(unit->conversion == SINGLE_CHAR || unit->conversion == PERCENT || unit->conversion == DECIMAL){
        val = format->buf;
    }else{
        val = format->value;
    }

    while (i < format->length)
    {
        if ((write(1, &val[i], 1) == WRITE_ERR))
            return WRITE_ERR;
        (*print_count)++;
        i++;
    }

    if (unit->left_align)
    {
        if (pad(print_count, format->space_paading, ' ') == WRITE_ERR)
            return WRITE_ERR;
    }
    return 0;
}
// static void print_char(int *print_count, t_unit *unit, va_list *list)
// {
//     char c;
//     c = va_arg(*list, int);
//     // t_format format;

//     format.length = 1;
//     format.space_paading = unit->width - format.length;
//     format.value = &c;

//     print(print_count, unit, &format);
// }

// static void print_int(int *print_count, t_unit *unit, va_list *list)
// {
//     int n;
//     enum Sign sign = POSITIVE;
//     int length;
//     int zero_padding = 0;
//     int space_padding = 0;

//     n = va_arg(*list, int);
//     unsigned int u_n = n;

//     if (n < 0)
//     {
//         u_n = -n;
//         sign = NEGATIVE;
//     }

//     length = int_len(n);

//     if (unit->show_sign && sign == POSITIVE)
//     {
//         length++;
//     }

//     if (unit->precision == NUM_UNDEFINED)
//     {

//         if (unit->width > length)
//         {
//             if (unit->zero_pad && !unit->left_align)
//             {
//                 zero_padding = unit->width - length;
//             }
//             else
//             {
//                 space_padding = unit->width - length;
//             }
//         }
//     }
//     else
//     {
//         if (unit->width >= unit->precision)
//         {
//             if (unit->precision == 0)
//             {
//                 if (n == 0)
//                 {
//                     length = 0;
//                 }
//                 else
//                 {
//                     unit->precision = length;
//                 }
//             }
//             space_padding = unit->width - unit->precision;
//             // TO CHECK
//             zero_padding = unit->precision - length;
//             // printf("length: %d\npadding: %d\nprecision: %d\nzero_padding: %d\n", length, unit->precision, unit->width, zero_padding);
//             // printf("here: %d\n", unit->precision);
//         }
//         else
//         {
//             if (unit->precision > length)
//             {
//                 zero_padding = unit->precision - length;
//             }
//             else
//             {
//                 length = unit->precision;
//             }
//         }
//     }

//     if (!unit->left_align)
//     {
//         pad(print_count, space_padding, ' ');
//         if ((*print_count) == WRITE_ERR)
//             return;

//         pad(print_count, zero_padding, '0');
//         if ((*print_count) == WRITE_ERR)
//             return;
//     }

//     put_nbr(print_count, u_n, sign, unit);

//     if (unit->left_align)
//     {
//         pad(print_count, space_padding, ' ');
//         if ((*print_count) == WRITE_ERR)
//             return;
//     }
// }

static void print_unit(t_unit *unit, int *print_count, va_list *list)
{
    t_format format;

    init_format(&format, unit, list);
    
    print(print_count, unit, &format);
    // if (unit->conversion == PERCENT)
    // {
    //     print_percent(print_count);
    // }
    // else if (unit->conversion == STRING)
    // {
    //     print_string(print_count, unit, list);
    // }
    // else if (unit->conversion == SINGLE_CHAR)
    // {
    //     print_char(print_count, unit, list);
    // }
    // else if (unit->conversion == DECIMAL)
    // {
    //     print_int(print_count, unit, list);
    // }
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