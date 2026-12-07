# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alopez-t <alopez-t@student.42barcelona.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/03 11:02:58 by alopez-t          #+#    #+#              #
#    Updated: 2026/11/17 09:14:00 by alopez-t         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= libft.a
CC		= cc
CFLAGS		= -Wall -Wextra -Werror
AR		= ar rcs
RM		= rm -rf

INC_DIR		= includes
SRC_DIR		= srcs
OBJ_DIR		= objs

INCLUDES	= -I $(INC_DIR) -I .

# --- Libft Core Sources ---
SRCS_LIBFT	= srcs/libft/ft_isalpha.c \
		  srcs/libft/ft_isdigit.c \
		  srcs/libft/ft_isalnum.c \
		  srcs/libft/ft_isascii.c \
		  srcs/libft/ft_isprint.c \
		  srcs/libft/ft_strlen.c \
		  srcs/libft/ft_memset.c \
		  srcs/libft/ft_bzero.c \
		  srcs/libft/ft_memcpy.c \
		  srcs/libft/ft_memmove.c \
		  srcs/libft/ft_strlcpy.c \
		  srcs/libft/ft_strlcat.c \
		  srcs/libft/ft_toupper.c \
		  srcs/libft/ft_tolower.c \
		  srcs/libft/ft_strchr.c \
		  srcs/libft/ft_strrchr.c \
		  srcs/libft/ft_strncmp.c \
		  srcs/libft/ft_memchr.c \
		  srcs/libft/ft_memcmp.c \
		  srcs/libft/ft_strnstr.c \
		  srcs/libft/ft_atoi.c \
		  srcs/libft/ft_calloc.c \
		  srcs/libft/ft_strdup.c \
		  srcs/libft/ft_substr.c \
		  srcs/libft/ft_strjoin.c \
		  srcs/libft/ft_strtrim.c \
		  srcs/libft/ft_split.c \
		  srcs/libft/ft_itoa.c \
		  srcs/libft/ft_strmapi.c \
		  srcs/libft/ft_striteri.c \
		  srcs/libft/ft_putchar_fd.c \
		  srcs/libft/ft_putstr_fd.c \
		  srcs/libft/ft_putendl_fd.c \
		  srcs/libft/ft_putnbr_fd.c \
		  srcs/libft/ft_lstnew.c \
		  srcs/libft/ft_lstadd_front.c \
		  srcs/libft/ft_lstsize.c \
		  srcs/libft/ft_lstlast.c \
		  srcs/libft/ft_lstadd_back.c \
		  srcs/libft/ft_lstdelone.c \
		  srcs/libft/ft_lstclear.c \
		  srcs/libft/ft_lstiter.c \
		  srcs/libft/ft_lstmap.c

# --- ft_printf Sources ---
SRCS_PRINTF	= srcs/ft_printf/ft_printf.c \
		  srcs/ft_printf/helpers.c \
		  srcs/ft_printf/ft_print_universal.c \
		  srcs/ft_printf/ft_print_char.c \
		  srcs/ft_printf/ft_print_string.c \
		  srcs/ft_printf/ft_print_percent.c \
		  srcs/ft_printf/ft_print_int.c \
		  srcs/ft_printf/ft_print_unsigned.c \
		  srcs/ft_printf/ft_print_hex.c \
		  srcs/ft_printf/ft_print_pointer.c

# --- get_next_line Sources ---
SRCS_GNL	= srcs/get_next_line/get_next_line.c \
		  srcs/get_next_line/get_next_line_utils.c

SRCS		= $(SRCS_LIBFT) $(SRCS_PRINTF) $(SRCS_GNL)

OBJS		= $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

HEADERS		= $(INC_DIR)/libft.h $(INC_DIR)/ft_printf.h $(INC_DIR)/get_next_line.h

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
