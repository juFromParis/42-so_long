# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/21 12:20:00 by jderachi          #+#    #+#              #
#    Updated: 2025/10/27 15:47:47 by jderachi         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Program name
NAME = so_long

# Compiler and flags
CC     = cc
CFLAGS = -Wall -Wextra -Werror -g

# Colors
GREEN  = \033[32m
RED    = \033[31m
YELLOW = \033[33m
RESET  = \033[0m

RM = rm -f

# Detect OS
UNAME_S := $(shell uname -s)

# MiniLibX (auto-select per OS)
ifeq ($(UNAME_S),Darwin)
	MLX_DIR   = ./mlx_macos
	MLX_LIB   = $(MLX_DIR)/libmlx.a
	MLX_FLAGS = -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit
else ifeq ($(UNAME_S),Linux)
	MLX_DIR   = ./minilibx-linux
	MLX_LIB   = $(MLX_DIR)/libmlx.a
	MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz
else
	$(error OS non supporté : $(UNAME_S))
endif

# Includes
INCLUDES = -I./includes -I$(MLX_DIR)

# Sources
SRCS = \
	src/main.c \
	src/read.c \
	src/init.c \
	src/map.c \
	src/control.c \
	src/game.c \
	src/bloc.c \
	src/move.c \
	src/reset.c \
	src/utils.c \
	src/get_next_line.c \
	src/ft_memset.c \
	src/ft_printf.c \
	src/ft_putchar.c \
	src/ft_putstr.c \
	src/ft_putnbr.c \
	src/exit.c

# Objects
OBJS = $(SRCS:.c=.o)

# Rules
all: $(MLX_LIB) $(NAME)

# Compile MLX_LIB
$(MLX_LIB):
	@$(MAKE) -C $(MLX_DIR) all CFLAGS="-O3 -Wno-unused-result" >/dev/null 2>&1 || true
	@test -f $(MLX_LIB) || (echo "$(RED)✗ libmlx.a non trouvée dans $(MLX_DIR).$(RESET)"; exit 1)
	@echo "$(GREEN)✓ MiniLibX ($(notdir $(MLX_DIR))) compilé avec succès !$(RESET)"

# Compile SO_LONG
$(NAME): $(OBJS) $(MLX_LIB)
	@$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) compilé avec succès !$(RESET)"
	@echo "$(GREEN)✓ Enjoy ! ;)$(RESET)"

# Compile each .c file into a .o file
%.o: %.c
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Cleans
clean:
	@$(RM) $(OBJS)
	@$(MAKE) -C $(MLX_DIR) clean >/dev/null 2>&1 || true
	@echo "$(YELLOW)✓ Fichiers objets supprimés !$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@$(RM) $(MLX_LIB)
	@echo "$(YELLOW)✓ $(NAME) et MiniLibX nettoyés !$(RESET)"

re: fclean all

.PHONY: all clean fclean re asan
