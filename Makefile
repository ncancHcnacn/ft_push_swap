NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC = ps.c \
	  srcs/utils/basic_utils.c \
	  srcs/utils/lst_utils.c \
	  srcs/utils/split_utils.c \
	  srcs/utils/printf_utils/m_printf.c \
	  srcs/utils/printf_utils/printf_utils.c \
	  srcs/program_manager/bench.c \
	  srcs/program_manager/args_manager.c \
	  srcs/program_manager/method_selection.c \
	  srcs/operations/swap.c \
	  srcs/operations/push.c \
	  srcs/operations/rotate.c \
	  srcs/operations/reverse_rotate.c \
	  srcs/algo/simple/simple_sort.c \
	  srcs/algo/medium/medium_sort.c \
	  srcs/algo/complex/complex_sort.c \
	  srcs/algo/sort_utils/sort_utils1.c \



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
