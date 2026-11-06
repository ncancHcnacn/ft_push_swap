NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC = ps.c \
	  disorder.c \
	  srcs/utils/basic_utils.c \
	  srcs/utils/print_utils.c \
	  srcs/utils/lst_utils.c \
	  srcs/utils/split_utils.c \
	  srcs/utils/printf_utils/m_printf.c \
	  srcs/utils/printf_utils/printf_utils.c \

OBJ = $(SRC:.c=.o)

%.o:		%.c
			$(CC) $(CFLAGS) -c $< -o $@

$(NAME):		$(OBJ)
			$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

all: $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
