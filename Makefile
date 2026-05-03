CC     = cc
NAME   = libftprintf.a

SRCS   = ft_printf.c \
			utils.c \
			hex.c \

OBJS   = $(SRCS:.c=.o)
CFLAGS = -Wall -Wextra -Werror -g

all: $(NAME)

$(NAME): $(OBJS) ft_printf.h
	ar rcs $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(FLAGS) -c $< -o $@

run: $(NAME)
	$(CC) $(FLAGS) -g main.c -L. -lftprintf -o test

clean:
	rm -rf $(OBJS)
	rm -rf test

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re run
