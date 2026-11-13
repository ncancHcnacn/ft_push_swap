NAME		= push_swap
BONUS_NAME	= checker
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRC			= ps.c \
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
			  srcs/algo/sort_utils/sort_utils.c \
			  srcs/algo/sort_utils/low_list_algo.c \
			  srcs/algo/medium/medium_utils1.c \
			  srcs/algo/medium/medium_utils2.c \
			  srcs/algo/simple/simple_utils1.c \
			  srcs/algo/simple/simple_utils2.c \
			  srcs/algo/simple/for_the_norm.c \

BONUS_SRC	= bonus/checker.c \
			  bonus/operations/push.c \
			  bonus/operations/reverse_rotate.c \
			  bonus/operations/rotate.c \
			  bonus/operations/swap.c \
			  bonus/utils/gnl_utils/gnl.c \
			  bonus/utils/gnl_utils/gnl_utils.c \
			  bonus/utils/printf_utils/m_printf.c \
			  bonus/utils/printf_utils/printf_utils.c \
			  bonus/utils/utils/basic_utils.c \
			  bonus/utils/utils/lst_utils.c \
			  bonus/utils/utils/split_utils.c \
			  bonus/utils/utils/prog_utils.c \

OBJ			= $(SRC:.c=.o)
BONUS_OBJ	= $(BONUS_SRC:.c=.o)

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJ)
	$(CC) $(CFLAGS) $(BONUS_OBJ) -o $(BONUS_NAME)

clean:
	rm -f $(OBJ) $(BONUS_OBJ)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
