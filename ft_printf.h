#ifndef PRINT_F

#define PRINT_F

#include <stdio.h>
#include <limits.h>
#include <unistd.h>

enum Conversion {
    SINGLE_CHAR,
    STRING,
    POINTER,
    DECIMAL,
    INTEGER,
    UNSIGNED,
    UPPER_HEXA,
    LOWER_HEXA,
    PERCENT
};

enum Flag{
    LEFT_ALIGN,
    ZERO_PADD,
    ALT_FORM,
    SHOW_SIGN,
    SPACE,
};


typedef struct s_unit
{
    int left_align;
    int zero_pad;
    int alt_form;
    int show_sign;
    int space;

    int width;
    int precision;

    enum Conversion conversion;
}   t_unit;

// %[flags][width][.precision][length]conversion

enum State{
    Litteral,
    Flag,
    Width,
    Conversion
};

int	ft_atoi(const char **s);
int ft_printf(const char *, ...);


#endif
