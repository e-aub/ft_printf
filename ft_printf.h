#ifndef PRINT_F

#define PRINT_F

#include <stdio.h>
#include <limits.h>
#include <unistd.h>
#include <stdarg.h>

#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define RESET "\033[0m"

#define lower_hex "0123456789abcdef"
#define upper_hex "0123456789ABCDEF"


enum Conversion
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
};

enum num_state
{
    NUM_UNDEFINED = -2,
    NUM_ERROR = -1,
    DEFAULT = 0
};

enum BOOLEAN
{
    TRUE = 1,
    FALSE = 0
};

enum WRITE_ERR
{
    WRITE_ERR = -1
};

enum Flag
{
    LEFT_ALIGN,
    ZERO_PADD,
    ALT_FORM,
    SHOW_SIGN,
    SPACE,
};

enum Sign
{
    POSITIVE = 1,
    NEGATIVE = -1,
    SIGN_UNDEFINED = 0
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
} t_unit;

typedef struct s_format
{
    int print_count;
    int length;
    int precision_zeroes;
    int sign_len;
    enum Sign sign; 
    int prefix_len;
    int width_zeroes;
    int space_paading;
    char* value;
    char    buf[50];
} t_format;
// %[flags][width][.precision][length]conversion

enum State
{
    Litteral,
    Flag,
    Width,
    Conversion
};

void parse_flags(const char **s, t_unit *unit);
void parse_width(const char **s, t_unit *unit);
void parse_precision(const char **s, t_unit *unit);
void parse_conversion(const char **s, t_unit *unit);
int parse_unit(const char **s, t_unit *unit);
void init_unit(t_unit *unit);



int ft_atoi(const char **s);
int ft_printf(const char *, ...);
void itoatob(unsigned int u_n, char dest[50], int *i);
void c_cpy(char c, char *s);
int max_of(int a, int b);
int min_of(int a, int b);
void ft_to_hex(unsigned int n, char dest[50], int *i, enum BOOLEAN upper);
size_t ft_strlen(const char *s);



#endif
