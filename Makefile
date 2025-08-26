# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/26 15:56:20 by pprejith          #+#    #+#              #
#    Updated: 2025/08/26 15:59:09 by pprejith         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME	= pipex
CC		= cc
CFLAGS	= -Wall -Wextra -Werror
LIBFT	= libft/libft.a

SRCS	= main.c pipex.c pipex_utils.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -Llibft -lft -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I. -Ilibft -c $< -o $@

$(LIBFT):
	make -C libft

clean:
	rm -f $(OBJS)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all
