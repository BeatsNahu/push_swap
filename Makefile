NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Iincludes -I$(LIBFT_DIR) -I$(LIBFT_DIR)/includes

# Archivos fuente del proyecto principal
SRC			= srcs/main.c \
			  srcs/parsing/argument_validator.c \
			  srcs/parsing/space_treatment.c \
			  srcs/parsing/ft_atoi_hardened.c \
			  srcs/stack/create_list.c \
			  srcs/stack/free_stack.c \
			  srcs/stack/indexer.c \
			  srcs/stack/utils.c \
			  srcs/stack/print_bench.c \
			  srcs/moves/push_moves.c \
			  srcs/moves/rotate_moves.c \
			  srcs/moves/r_rotate_moves.c \
			  srcs/moves/swap_moves.c \
			  srcs/algorithms/disorder.c \
			  srcs/algorithms/simple.c \
			  srcs/algorithms/three_nums.c \
			  srcs/algorithms/medium.c \
			  srcs/algorithms/complex.c \
			  srcs/algorithms/adaptative.c

OBJ			= $(SRC:.c=.o)

# Archivos fuente del bonus (checker)
BONUS_SRC	= bonus/checker.c \
			  bonus/execute_op.c \
			  bonus/moves_bonus/push_moves_bonus.c \
			  bonus/moves_bonus/swap_moves_bonus.c \
			  bonus/moves_bonus/rotate_moves_bonus.c \
			  bonus/moves_bonus/r_rotate_moves_bonus.c \
			  srcs/parsing/argument_validator.c \
			  srcs/parsing/space_treatment.c \
			  srcs/parsing/ft_atoi_hardened.c \
			  srcs/stack/create_list.c \
			  srcs/stack/free_stack.c \
			  srcs/stack/utils.c \
			  srcs/algorithms/disorder.c

BONUS_OBJ	= $(BONUS_SRC:.c=.o)

# Ruta y archivo de la libft
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

all: $(NAME)

# Compila la libft llamando a su propio Makefile
$(LIBFT):
	@make -C $(LIBFT_DIR)

# Compila el ejecutable principal enlazándolo con la libft
$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

# Compila el ejecutable bonus checker
bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(BONUS_OBJ) $(LIBFT) -o $(BONUS_NAME)

# Regla genérica para compilar los .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@make -C $(LIBFT_DIR) clean
	rm -f $(OBJ) $(BONUS_OBJ)

fclean: clean
	@make -C $(LIBFT_DIR) fclean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all clean fclean re bonus
