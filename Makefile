NAME		= libftprintf.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

BONUS_SRCS	= ft_printf_bonus.c \
			  ft_parse_bonus.c \
			  ft_extract_bonus.c \
			  ft_extract_num_bonus.c \
			  ft_format_bonus.c \
			  ft_print_bonus.c \
			  ft_write_bonus.c \
			  ft_numbers_bonus.c \
			  ft_utils_bonus.c

BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

bonus: $(BONUS_OBJS)
	ar rcs $(NAME) $(BONUS_OBJS)

%.o: %.c ft_printf_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean bonus

.PHONY: bonus clean fclean re
