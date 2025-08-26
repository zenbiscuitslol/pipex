# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/26 15:56:20 by pprejith          #+#    #+#              #
#    Updated: 2025/08/26 20:46:57 by pprejith         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME	= pipex
CC		= cc
CFLAGS	= -Wall -Wextra -Werror
LIBFT	= includes/libft/libft.a

SRCS	= src/processes.c src/pipex.c src/pipex_utils.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -Lincludes/libft -lft -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I. -Iincludes/libft -c $< -o $@

$(LIBFT):
	make -C includes/libft

clean:
	rm -f $(OBJS)
	make -C includes/libft clean

fclean: clean
	rm -f $(NAME)
	make -C includes/libft fclean

re: fclean all
