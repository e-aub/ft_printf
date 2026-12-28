NAME		= libftprintf.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
AR			= ar rcs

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

all: $(NAME)

$(NAME): $(OBJS)
	rm -f $(NAME) .bonus
	$(AR) $(NAME) $(OBJS)

bonus: .bonus

.bonus: $(BONUS_OBJS)
	rm -f $(NAME)
	$(AR) $(NAME) $(BONUS_OBJS)
	touch .bonus

%_bonus.o: %_bonus.c ft_printf_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS) .bonus

fclean: clean
	rm -f $(NAME)

re: fclean all
