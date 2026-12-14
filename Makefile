NAME		= libftprintf.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= ft_printf.c \
			  ft_parse.c \
			  ft_extract.c \
			  ft_extract_num.c \
			  ft_format.c \
			  ft_print.c \
			  ft_write.c \
			  ft_numbers.c \
			  ft_utils.c

BONUS_SRCS	= ft_printf_bonus.c \
			  ft_parse_bonus.c \
			  ft_extract_bonus.c \
			  ft_extract_num_bonus.c \
			  ft_format_bonus.c \
			  ft_print_bonus.c \
			  ft_write_bonus.c \
			  ft_numbers_bonus.c \
			  ft_utils_bonus.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

ifdef WITH_BONUS
LIB_OBJS	= $(BONUS_OBJS)
else
LIB_OBJS	= $(OBJS)
endif

all: $(NAME)

$(NAME): $(LIB_OBJS)
	rm -f $(NAME)
	ar rcs $(NAME) $(LIB_OBJS)

bonus:
	$(MAKE) WITH_BONUS=1 $(NAME)

%_bonus.o: %_bonus.c ft_printf_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
