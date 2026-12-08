
// #include "ft_printf.h"
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <ctype.h>
// #include <limits.h>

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
//     {
//         fread(output, 1, *len, capture.file);
//         output[*len] = '\0';
//     }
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
//     output_match = (libc_out && ft_out
//             && libc_len == ft_len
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
//     /* %x - BASIC HEXADECIMAL                   */
//     /* ========================================= */

//     TEST("|%x|", 0u);
//     TEST("|%x|", 1u);
//     TEST("|%x|", 2u);
//     TEST("|%x|", 9u);
//     TEST("|%x|", 10u);
//     TEST("|%x|", 15u);
//     TEST("|%x|", 16u);
//     TEST("|%x|", 17u);
//     TEST("|%x|", 31u);
//     TEST("|%x|", 32u);
//     TEST("|%x|", 42u);
//     TEST("|%x|", 99u);
//     TEST("|%x|", 100u);
//     TEST("|%x|", 255u);
//     TEST("|%x|", 256u);
//     TEST("|%x|", 4095u);
//     TEST("|%x|", 4096u);
//     TEST("|%x|", 65535u);
//     TEST("|%x|", 65536u);

//     TEST("|%x|", 123456u);
//     TEST("|%x|", 123456789u);
//     TEST("|%x|", 1000000000u);
//     TEST("|%x|", UINT_MAX);

//     /* ========================================= */
//     /* %X - UPPERCASE HEXADECIMAL                */
//     /* ========================================= */

//     TEST("|%X|", 0u);
//     TEST("|%X|", 1u);
//     TEST("|%X|", 9u);
//     TEST("|%X|", 10u);
//     TEST("|%X|", 15u);
//     TEST("|%X|", 16u);
//     TEST("|%X|", 17u);
//     TEST("|%X|", 31u);
//     TEST("|%X|", 42u);
//     TEST("|%X|", 99u);
//     TEST("|%X|", 255u);
//     TEST("|%X|", 256u);
//     TEST("|%X|", 4095u);
//     TEST("|%X|", 4096u);
//     TEST("|%X|", 65535u);
//     TEST("|%X|", 65536u);

//     TEST("|%X|", 123456u);
//     TEST("|%X|", 123456789u);
//     TEST("|%X|", 1000000000u);
//     TEST("|%X|", UINT_MAX);

//     /* ========================================= */
//     /* %x - WIDTH                               */
//     /* ========================================= */

//     TEST("|%1x|", 42u);
//     TEST("|%2x|", 42u);
//     TEST("|%3x|", 42u);
//     TEST("|%4x|", 42u);
//     TEST("|%5x|", 42u);
//     TEST("|%10x|", 42u);
//     TEST("|%15x|", 42u);

//     TEST("|%5x|", 0u);
//     TEST("|%5x|", 255u);
//     TEST("|%5x|", 65535u);
//     TEST("|%10x|", UINT_MAX);

//     /* ========================================= */
//     /* %X - WIDTH                               */
//     /* ========================================= */

//     TEST("|%1X|", 42u);
//     TEST("|%2X|", 42u);
//     TEST("|%3X|", 42u);
//     TEST("|%4X|", 42u);
//     TEST("|%5X|", 42u);
//     TEST("|%10X|", 42u);
//     TEST("|%15X|", 42u);

//     TEST("|%5X|", 0u);
//     TEST("|%5X|", 255u);
//     TEST("|%5X|", 65535u);
//     TEST("|%10X|", UINT_MAX);

//     /* ========================================= */
//     /* LEFT ALIGNMENT                           */
//     /* ========================================= */

//     TEST("|%-1x|", 42u);
//     TEST("|%-2x|", 42u);
//     TEST("|%-5x|", 42u);
//     TEST("|%-10x|", 42u);
//     TEST("|%-15x|", 42u);

//     TEST("|%-5x|", 0u);
//     TEST("|%-5x|", 255u);
//     TEST("|%-10x|", UINT_MAX);

//     TEST("|%-1X|", 42u);
//     TEST("|%-2X|", 42u);
//     TEST("|%-5X|", 42u);
//     TEST("|%-10X|", 42u);
//     TEST("|%-15X|", 42u);

//     TEST("|%-5X|", 0u);
//     TEST("|%-5X|", 255u);
//     TEST("|%-10X|", UINT_MAX);

//     /* ========================================= */
//     /* ZERO PADDING                             */
//     /* ========================================= */

//     TEST("|%01x|", 42u);
//     TEST("|%02x|", 42u);
//     TEST("|%05x|", 42u);
//     TEST("|%010x|", 42u);
//     TEST("|%015x|", 42u);

//     TEST("|%05x|", 0u);
//     TEST("|%05x|", 255u);
//     TEST("|%010x|", UINT_MAX);

//     TEST("|%01X|", 42u);
//     TEST("|%02X|", 42u);
//     TEST("|%05X|", 42u);
//     TEST("|%010X|", 42u);
//     TEST("|%015X|", 42u);

//     TEST("|%05X|", 0u);
//     TEST("|%05X|", 255u);
//     TEST("|%010X|", UINT_MAX);

//     /* ========================================= */
//     /* ZERO FLAG + LEFT ALIGNMENT               */
//     /* ========================================= */

//     TEST("|%-05x|", 42u);
//     TEST("|%-010x|", 42u);
//     TEST("|%0-5x|", 42u);
//     TEST("|%0-10x|", 42u);

//     TEST("|%-05X|", 42u);
//     TEST("|%-010X|", 42u);
//     TEST("|%0-5X|", 42u);
//     TEST("|%0-10X|", 42u);

//     /* ========================================= */
//     /* PRECISION                                */
//     /* ========================================= */

//     TEST("|%.0x|", 0u);
//     TEST("|%.0x|", 1u);
//     TEST("|%.0x|", 42u);
//     TEST("|%.1x|", 42u);
//     TEST("|%.2x|", 42u);
//     TEST("|%.3x|", 42u);
//     TEST("|%.4x|", 42u);
//     TEST("|%.5x|", 42u);
//     TEST("|%.10x|", 42u);

//     TEST("|%.0x|", 255u);
//     TEST("|%.1x|", 255u);
//     TEST("|%.2x|", 255u);
//     TEST("|%.3x|", 255u);
//     TEST("|%.5x|", 65535u);
//     TEST("|%.10x|", UINT_MAX);

//     TEST("|%.0X|", 0u);
//     TEST("|%.0X|", 1u);
//     TEST("|%.0X|", 42u);
//     TEST("|%.1X|", 42u);
//     TEST("|%.2X|", 42u);
//     TEST("|%.3X|", 42u);
//     TEST("|%.4X|", 42u);
//     TEST("|%.5X|", 42u);
//     TEST("|%.10X|", 42u);

//     TEST("|%.0X|", 255u);
//     TEST("|%.1X|", 255u);
//     TEST("|%.2X|", 255u);
//     TEST("|%.3X|", 255u);
//     TEST("|%.5X|", 65535u);
//     TEST("|%.10X|", UINT_MAX);

//     /* ========================================= */
//     /* WIDTH + PRECISION                        */
//     /* ========================================= */

//     TEST("|%5.0x|", 0u);
//     TEST("|%5.0x|", 42u);
//     TEST("|%5.1x|", 42u);
//     TEST("|%5.2x|", 42u);
//     TEST("|%5.3x|", 42u);
//     TEST("|%5.5x|", 42u);
//     TEST("|%10.5x|", 42u);
//     TEST("|%10.10x|", 42u);

//     TEST("|%5.0x|", 255u);
//     TEST("|%5.3x|", 255u);
//     TEST("|%10.8x|", UINT_MAX);

//     TEST("|%5.0X|", 0u);
//     TEST("|%5.0X|", 42u);
//     TEST("|%5.1X|", 42u);
//     TEST("|%5.2X|", 42u);
//     TEST("|%5.3X|", 42u);
//     TEST("|%5.5X|", 42u);
//     TEST("|%10.5X|", 42u);
//     TEST("|%10.10X|", 42u);

//     TEST("|%5.0X|", 255u);
//     TEST("|%5.3X|", 255u);
//     TEST("|%10.8X|", UINT_MAX);

//     /* ========================================= */
//     /* PRECISION LARGER THAN WIDTH              */
//     /* ========================================= */

//     TEST("|%2.5x|", 42u);
//     TEST("|%3.8x|", 42u);
//     TEST("|%5.10x|", 42u);
//     TEST("|%2.5X|", 42u);
//     TEST("|%3.8X|", 42u);
//     TEST("|%5.10X|", 42u);

//     /* ========================================= */
//     /* LEFT ALIGNMENT + PRECISION               */
//     /* ========================================= */

//     TEST("|%-5.0x|", 0u);
//     TEST("|%-5.0x|", 42u);
//     TEST("|%-5.1x|", 42u);
//     TEST("|%-5.2x|", 42u);
//     TEST("|%-5.3x|", 42u);
//     TEST("|%-5.5x|", 42u);
//     TEST("|%-10.5x|", 42u);
//     TEST("|%-10.8x|", UINT_MAX);

//     TEST("|%-5.0X|", 0u);
//     TEST("|%-5.0X|", 42u);
//     TEST("|%-5.1X|", 42u);
//     TEST("|%-5.2X|", 42u);
//     TEST("|%-5.3X|", 42u);
//     TEST("|%-5.5X|", 42u);
//     TEST("|%-10.5X|", 42u);
//     TEST("|%-10.8X|", UINT_MAX);

//     /* ========================================= */
//     /* ZERO FLAG + PRECISION                    */
//     /* ========================================= */

//     TEST("|%05.0x|", 0u);
//     TEST("|%05.0x|", 42u);
//     TEST("|%05.3x|", 42u);
//     TEST("|%010.5x|", 42u);
//     TEST("|%015.10x|", 42u);
//     TEST("|%010.8x|", UINT_MAX);

//     TEST("|%05.0X|", 0u);
//     TEST("|%05.0X|", 42u);
//     TEST("|%05.3X|", 42u);
//     TEST("|%010.5X|", 42u);
//     TEST("|%015.10X|", 42u);
//     TEST("|%010.8X|", UINT_MAX);

//     /* ========================================= */
//     /* ZERO + LEFT ALIGNMENT + PRECISION        */
//     /* ========================================= */

//     TEST("|%-05.3x|", 42u);
//     TEST("|%-010.5x|", 42u);
//     TEST("|%-05.3X|", 42u);
//     TEST("|%-010.5X|", 42u);

//     /* ========================================= */
//     /* LARGE PRECISION                          */
//     /* ========================================= */

//     TEST("|%.15x|", 1u);
//     TEST("|%.20x|", 1u);
//     TEST("|%.30x|", 1u);
//     TEST("|%.15X|", 1u);
//     TEST("|%.20X|", 1u);
//     TEST("|%.30X|", 1u);

//     /* ========================================= */
//     /* HEXADECIMAL LETTER BOUNDARIES            */
//     /* ========================================= */

//     TEST("|%x|", 10u);
//     TEST("|%x|", 11u);
//     TEST("|%x|", 12u);
//     TEST("|%x|", 13u);
//     TEST("|%x|", 14u);
//     TEST("|%x|", 15u);

//     TEST("|%X|", 10u);
//     TEST("|%X|", 11u);
//     TEST("|%X|", 12u);
//     TEST("|%X|", 13u);
//     TEST("|%X|", 14u);
//     TEST("|%X|", 15u);

//     TEST("|%x|", 0xabcdefu);
//     TEST("|%X|", 0xabcdefu);
//     TEST("|%x|", 0xABCDEFu);
//     TEST("|%X|", 0xABCDEFu);

//     TEST("|%x|", 0x12345678u);
//     TEST("|%X|", 0x12345678u);
//     TEST("|%x|", 0xdeadbeefu);
//     TEST("|%X|", 0xdeadbeefu);

//     /* ========================================= */
//     /* MULTIPLE HEX CONVERSIONS                 */
//     /* ========================================= */

//     TEST("|%x %x|", 10u, 255u);
//     TEST("|%X %X|", 10u, 255u);
//     TEST("|%x %X|", 10u, 255u);
//     TEST("|%X %x|", 10u, 255u);

//     TEST("|%x %x %x|", 1u, 16u, 256u);
//     TEST("|%X %X %X|", 1u, 16u, 256u);

//     TEST("|%x %X %x %X|",
//         0xabcdefu, 0xabcdefu, 0x123456u, 0x123456u);

//     TEST("|%5x %10X|", 42u, 255u);
//     TEST("|%-5x %-10X|", 42u, 255u);
//     TEST("|%05x %010X|", 42u, 255u);
//     TEST("|%8.5x %10.8X|", 42u, UINT_MAX);

//     /* ========================================= */
//     /* MIXED CONVERSIONS                        */
//     /* ========================================= */

//     TEST("|%d %x %X|", 42, 42u, 42u);
//     TEST("|%s %x %X|", "hex", 255u, 255u);
//     TEST("|%c %x %X|", 'A', 255u, 255u);

//     TEST("|%d %x %s %X|",
//         -42, 0xabcdefu, "hello", 0x123456u);

//     TEST("|%5d|%10x|%-10X|",
//         42, 255u, 65535u);

//     TEST("|%c|%s|%d|%x|%X|",
//         'A', "test", -42, 255u, 65535u);

//     TEST("|%08d|%010x|%010X|",
//         42, 255u, 65535u);

//     /* ========================================= */
//     /* RETURN VALUE                             */
//     /* ========================================= */

//     TEST("|%x|%x|%X|", 1u, 22u, 333u);
//     TEST("|%10x|%5.3X|%-8x|", 42u, 255u, 1337u);

//     TEST("|%30.20x|", UINT_MAX);
//     TEST("|%30.20X|", UINT_MAX);

//     /* ========================================= */
//     /* TEXT WITHOUT CONVERSIONS                */
//     /* ========================================= */

//     TEST0("");
//     TEST0("plain text");
//     TEST0("no conversions here");
//     TEST0("%%%%");
//     TEST0("before hexadecimal after");

//     fprintf(stderr, "\n====================================\n");
//     fprintf(stderr, "TOTAL TESTS: %d\n", g_test_count);
//     fprintf(stderr, "====================================\n");

//     return (0);
// }
#include "ft_printf.h"

int main(){
    ft_printf("|%X|\n", 32);
    // printf("|%+8.5d|\n", 1337);


}