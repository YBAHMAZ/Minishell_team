# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/09 10:20:46 by hkhairi           #+#    #+#              #
#    Updated: 2025/04/09 10:58:18 by hkhairi          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell



SRC = main.c ./execution/executor.c

OBJ = $(SRC:.c=.o)
INC = -Iinclude

CC = cc
CFLAGS = -lreadline # -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
