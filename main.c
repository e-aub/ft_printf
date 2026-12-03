
// #include "ft_printf.h"
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <ctype.h>

// typedef struct s_capture
// {
//     FILE    *file;
//     int     saved_fd;
// }   t_capture;

// static int g_test_count = 0;

// static t_capture start_capture(void)
// {
//     t_capture capture;

//     fflush(stdout);
//     capture.file = tmpfile();
//     capture.saved_fd = dup(STDOUT_FILENO);
//     dup2(fileno(capture.file), STDOUT_FILENO);
//     return (capture);
// }

// static unsigned char *end_capture(t_capture capture, size_t *len)
// {
//     unsigned char *output;
//     long            size;

//     fflush(stdout);
//     dup2(capture.saved_fd, STDOUT_FILENO);
//     close(capture.saved_fd);
//     fseek(capture.file, 0, SEEK_END);
//     size = ftell(capture.file);
//     rewind(capture.file);
//     *len = (size_t)size;
//     output = malloc(*len + 1);
//     if (output)
//         fread(output, 1, *len, capture.file);
//     fclose(capture.file);
//     return (output);
// }

// static void print_output(const unsigned char *output, size_t len)
// {
//     size_t i;

//     fprintf(stderr, "\"");
//     i = 0;
//     while (i < len)
//     {
//         if (output[i] == '\0')
//             fprintf(stderr, "\\0");
//         else if (output[i] == '\n')
//             fprintf(stderr, "\\n");
//         else if (output[i] == '\t')
//             fprintf(stderr, "\\t");
//         else if (output[i] == '\r')
//             fprintf(stderr, "\\r");
//         else if (output[i] == '\\')
//             fprintf(stderr, "\\\\");
//         else if (output[i] == '"')
//             fprintf(stderr, "\\\"");
//         else if (isprint(output[i]))
//             fprintf(stderr, "%c", output[i]);
//         else
//             fprintf(stderr, "\\x%02x", output[i]);
//         i++;
//     }
//     fprintf(stderr, "\"");
// }

// static void report_test(
//     const char *format,
//     int libc_res,
//     int ft_res,
//     unsigned char *libc_out,
//     size_t libc_len,
//     unsigned char *ft_out,
//     size_t ft_len)
// {
//     int output_match;
//     int return_match;

//     g_test_count++;
//     output_match = (libc_len == ft_len
//             && memcmp(libc_out, ft_out, libc_len) == 0);
//     return_match = (libc_res == ft_res);

//     if (output_match && return_match)
//     {
//         fprintf(stderr, "[PASS] #%03d | %s\n",
//             g_test_count, format);
//     }
//     else
//     {
//         fprintf(stderr, "\n[FAIL] #%03d | %s\n",
//             g_test_count, format);
//         if (!output_match)
//         {
//             fprintf(stderr, "  libc output: ");
//             print_output(libc_out, libc_len);
//             fprintf(stderr, "\n  ft output:   ");
//             print_output(ft_out, ft_len);
//             fprintf(stderr, "\n");
//         }
//         if (!return_match)
//         {
//             fprintf(stderr, "  libc return: %d\n", libc_res);
//             fprintf(stderr, "  ft return:   %d\n", ft_res);
//         }
//         fprintf(stderr, "\n");
//     }
//     free(libc_out);
//     free(ft_out);
// }

// #define TEST(fmt, ...) do { \
//     t_capture cap; \
//     unsigned char *libc_out; \
//     unsigned char *ft_out; \
//     size_t libc_len; \
//     size_t ft_len; \
//     int libc_res; \
//     int ft_res; \
//     cap = start_capture(); \
//     libc_res = printf(fmt, __VA_ARGS__); \
//     libc_out = end_capture(cap, &libc_len); \
//     cap = start_capture(); \
//     ft_res = ft_printf(fmt, __VA_ARGS__); \
//     ft_out = end_capture(cap, &ft_len); \
//     report_test(fmt, libc_res, ft_res, \
//         libc_out, libc_len, ft_out, ft_len); \
// } while (0)

// #define TEST0(fmt) do { \
//     t_capture cap; \
//     unsigned char *libc_out; \
//     unsigned char *ft_out; \
//     size_t libc_len; \
//     size_t ft_len; \
//     int libc_res; \
//     int ft_res; \
//     cap = start_capture(); \
//     libc_res = printf(fmt); \
//     libc_out = end_capture(cap, &libc_len); \
//     cap = start_capture(); \
//     ft_res = ft_printf(fmt); \
//     ft_out = end_capture(cap, &ft_len); \
//     report_test(fmt, libc_res, ft_res, \
//         libc_out, libc_len, ft_out, ft_len); \
// } while (0)

// int main(void)
// {
//     /* ========================================= */
//     /* %c                                       */
//     /* ========================================= */

//     TEST("|%c|", 'A');
//     TEST("|%c|", 'z');
//     TEST("|%c|", '0');
//     TEST("|%c|", ' ');
//     TEST("|%c|", '\n');
//     TEST("|%c|", '\0');

//     /* Width */

//     TEST("|%1c|", 'A');
//     TEST("|%5c|", 'A');
//     TEST("|%10c|", 'A');
//     TEST("|%-5c|", 'A');
//     TEST("|%-10c|", 'A');

//     /* Zero flag */

//     TEST("|%05c|", 'A');
//     TEST("|%0-5c|", 'A');
//     TEST("|%-05c|", 'A');

//     /* ========================================= */
//     /* %%                                       */
//     /* ========================================= */

//     TEST0("|%%|");
//     TEST0("|%%%%|");
//     TEST0("|%%%%%%|");
//     TEST0("before %% after");
//     TEST0("%%%% %%%% %%%%");

//     /* Width */

//     TEST0("|%5%|");
//     TEST0("|%-5%|");

//     /* ========================================= */
//     /* %s                                       */
//     /* ========================================= */

//     TEST("|%s|", "hello");
//     TEST("|%s|", "42");
//     TEST("|%s|", "");
//     TEST("|%s|", "a");
//     TEST("|%s|", "Hello World!");

//     /* Width */

//     TEST("|%1s|", "hello");
//     TEST("|%5s|", "hello");
//     TEST("|%10s|", "hello");
//     TEST("|%-5s|", "hello");
//     TEST("|%-10s|", "hello");

//     /* Precision */

//     TEST("|%.0s|", "hello");
//     TEST("|%.1s|", "hello");
//     TEST("|%.2s|", "hello");
//     TEST("|%.3s|", "hello");
//     TEST("|%.5s|", "hello");
//     TEST("|%.10s|", "hello");

//     /* Width + precision */

//     TEST("|%5.0s|", "hello");
//     TEST("|%5.1s|", "hello");
//     TEST("|%5.2s|", "hello");
//     TEST("|%5.3s|", "hello");
//     TEST("|%5.5s|", "hello");
//     TEST("|%10.3s|", "hello");

//     /* Left alignment + precision */

//     TEST("|%-5.0s|", "hello");
//     TEST("|%-5.1s|", "hello");
//     TEST("|%-5.2s|", "hello");
//     TEST("|%-5.3s|", "hello");
//     TEST("|%-10.3s|", "hello");

//     /* Width smaller than string */

//     TEST("|%2.5s|", "hello");
//     TEST("|%-2.5s|", "hello");
//     TEST("|%3.10s|", "hello");

//     /* ========================================= */
//     /* %d                                       */
//     /* ========================================= */

//     TEST("|%d|", 0);
//     TEST("|%d|", 1);
//     TEST("|%d|", -1);
//     TEST("|%d|", 42);
//     TEST("|%d|", -42);
//     TEST("|%d|", 1337);
//     TEST("|%d|", -1337);
//     TEST("|%d|", INT_MAX);
//     TEST("|%d|", INT_MIN);

//     /* Width */

//     TEST("|%1d|", 42);
//     TEST("|%5d|", 42);
//     TEST("|%10d|", 42);
//     TEST("|%5d|", -42);
//     TEST("|%10d|", -42);

//     /* Left alignment */

//     TEST("|%-5d|", 42);
//     TEST("|%-10d|", 42);
//     TEST("|%-5d|", -42);
//     TEST("|%-10d|", -42);

//     /* Zero padding */

//     TEST("|%05d|", 42);
//     TEST("|%010d|", 42);
//     TEST("|%05d|", -42);
//     TEST("|%010d|", -42);
//     TEST("|%0-5d|", 42);
//     TEST("|%-05d|", 42);

//     /* Precision */

//     TEST("|%.0d|", 0);
//     TEST("|%.0d|", 42);
//     TEST("|%.0d|", -42);
//     TEST("|%.1d|", 42);
//     TEST("|%.2d|", 42);
//     TEST("|%.3d|", 42);
//     TEST("|%.5d|", 42);
//     TEST("|%.5d|", -42);
//     TEST("|%.10d|", 42);

//     /* Width + precision */

//     TEST("|%5.0d|", 0);
//     TEST("|%5.0d|", 42);
//     TEST("|%5.1d|", 42);
//     TEST("|%5.2d|", 42);
//     TEST("|%5.3d|", 42);
//     TEST("|%5.5d|", 42);
//     TEST("|%10.5d|", 42);

//     /* Negative numbers + precision */

//     TEST("|%5.3d|", -42);
//     TEST("|%10.5d|", -42);
//     TEST("|%5.5d|", -42);
//     TEST("|%10.10d|", -42);

//     /* Zero flag + precision */

//     TEST("|%05.3d|", 42);
//     TEST("|%010.5d|", 42);
//     TEST("|%05.3d|", -42);
//     TEST("|%010.5d|", -42);
//     TEST("|%0.5d|", 42);
//     TEST("|%0.0d|", 0);

//     /* Left alignment + precision */

//     TEST("|%-5.0d|", 0);
//     TEST("|%-5.3d|", 42);
//     TEST("|%-10.5d|", 42);
//     TEST("|%-5.3d|", -42);
//     TEST("|%-10.5d|", -42);

//     /* ========================================= */
//     /* BONUS: + flag                            */
//     /* ========================================= */

//     TEST("|%+d|", 42);
//     TEST("|%+d|", -42);
//     TEST("|%+d|", 0);

//     TEST("|%+5d|", 42);
//     TEST("|%+5d|", -42);
//     TEST("|%+10d|", 42);
//     TEST("|%+10d|", -42);

//     TEST("|%+05d|", 42);
//     TEST("|%+05d|", -42);
//     TEST("|%+010d|", 42);
//     TEST("|%+010d|", -42);

//     TEST("|%+.0d|", 0);
//     TEST("|%+.3d|", 42);
//     TEST("|%+.3d|", -42);

//     TEST("|%+5.3d|", 42);
//     TEST("|%+5.3d|", -42);
//     TEST("|%+10.5d|", 42);
//     TEST("|%+010.5d|", 42);

//     /* ========================================= */
//     /* BONUS: space flag                        */
//     /* ========================================= */

//     TEST("|% d|", 42);
//     TEST("|% d|", -42);
//     TEST("|% d|", 0);

//     TEST("|% 5d|", 42);
//     TEST("|% 5d|", -42);
//     TEST("|% 10d|", 42);

//     TEST("|% 05d|", 42);
//     TEST("|% 05d|", -42);

//     TEST("|% .0d|", 0);
//     TEST("|% .3d|", 42);
//     TEST("|% 5.3d|", 42);
//     TEST("|% 10.5d|", -42);

//     /* ========================================= */
//     /* BONUS: flag combinations                 */
//     /* ========================================= */

//     /* + and space */

//     TEST("|%+ d|", 42);
//     TEST("|% +d|", 42);
//     TEST("|%+ 5d|", 42);
//     TEST("|% +05d|", 42);

//     /* - and 0 */

//     TEST("|%-05d|", 42);
//     TEST("|%-010d|", 42);
//     TEST("|%-05d|", -42);
//     TEST("|%-010d|", -42);

//     /* +, 0 and width */

//     TEST("|%+05d|", 42);
//     TEST("|%+010d|", 42);
//     TEST("|%+05d|", -42);
//     TEST("|%+010d|", -42);

//     /* +, width and precision */

//     TEST("|%+5.3d|", 42);
//     TEST("|%+10.5d|", 42);
//     TEST("|%+5.3d|", -42);
//     TEST("|%+10.5d|", -42);

//     /* Space, width and precision */

//     TEST("|% 5.3d|", 42);
//     TEST("|% 10.5d|", 42);
//     TEST("|% 5.3d|", -42);

//     /* - and precision */

//     TEST("|%-5.3d|", 42);
//     TEST("|%-10.5d|", 42);
//     TEST("|%-5.3d|", -42);

//     /* All relevant flags together */

//     TEST("|%-+10d|", 42);
//     TEST("|%-+10d|", -42);
//     TEST("|%-+10.5d|", 42);
//     TEST("|%-+10.5d|", -42);

//     /* ========================================= */
//     /* Mixed conversions                        */
//     /* ========================================= */

//     TEST("|%c %s %d|", 'A', "hello", 42);
//     TEST("|%d %c %s|", -1337, 'Z', "test");
//     TEST("|%s %d %c|", "42", 42, '!');
//     TEST("|%c%c%c|", 'a', 'b', 'c');
//     TEST("|%d%d%d|", 1, 22, 333);

//     TEST("|%5c|%-10.3s|%+010d|", 'A', "hello", 1337);
//     TEST("|%c|%s|%+d|", 'X', "printf", -42);
//     TEST("|%-5c|%-10.5s|%-+10.5d|", 'A', "hello", 42);

//     /* ========================================= */
//     /* Return value                              */
//     /* ========================================= */

//     TEST("|%d|%d|%d|", 1, 22, 333);
//     TEST("|%10d|%5.3d|%-+8d|", 42, -42, 1337);

//     TEST0("");
//     TEST0("plain text");
//     TEST0("no conversions here");
//     TEST0("%%%%");

//     return (0);
// }

#include <stdio.h>
#include "ft_printf.h"

void ft_to_hex(unsigned int n, char *buf, int *i)
{
    static char *hex = upper_hex;
    if (n == 0)
    {
        if (i == 0)
        {
            buf[0] = '0';
            buf[1] = '\0';
            *i = 1;
        }
        return;
    }
    else
    {

        int nibble = n & 15;
        buf[*i] = hex[nibble];
        *i = (*i) + 1;
        buf[*i] = '\0';
        ft_to_hex(n >> 4, buf, i);
    }
}

#include "ft_printf.h"
int main()
{
    char hex[50];
    int length = 0;
    ft_to_hex(255, hex, &length);

    printf("%s\n", hex);
}
