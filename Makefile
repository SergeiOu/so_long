# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sounania <sounania@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/10 17:40:21 by sounania          #+#    #+#              #
#    Updated: 2025/11/10 17:40:21 by sounania         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME           = so_long

LIBFT_DIR      = ./libft
LIBFT          = $(LIBFT_DIR)/libft.a

MINILIBX_DIR   = ./minilibx-linux
MLX_LIB        = $(MINILIBX_DIR)/libmlx.a

CC             = clang
CFLAGS         = -Wall -Wextra -Werror -I. -I$(MINILIBX_DIR) -I$(LIBFT_DIR)
LDFLAGS        = -L$(MINILIBX_DIR)
LDLIBS         = -lmlx -lXext -lX11

SRCS           = so_long.c \
                 ft_check_map.c \
                 ft_close_game.c \
                 ft_free_memory.c \
                 ft_handle_input.c \
                 ft_init_game.c \
                 ft_init_map.c \
                 ft_render_map.c \
                 ft_utils.c \
				 ft_edge_handle.c \
				 ft_map_utils.c \
				 ft_flood.c

OBJS           = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX_LIB) $(OBJS)
	$(CC) $(OBJS) $(LIBFT) $(LDFLAGS) $(LDLIBS) -o $@

%.o: %.c so_long.h
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	@$(MAKE) -sC $(LIBFT_DIR)

$(MLX_LIB):
	@$(MAKE) -sC $(MINILIBX_DIR)

clean:
	@$(MAKE) -sC $(LIBFT_DIR) clean
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)
	@$(MAKE) -sC $(LIBFT_DIR) fclean

re: fclean all

run: $(NAME)
	@./$(NAME) maps/valid/map4.ber

.PHONY: all clean fclean re run
