# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/11 19:19:02 by hkhairi           #+#    #+#              #
#    Updated: 2025/04/24 13:58:48 by hkhairi          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = #-Wall -Wextra -Werror 

SRC = main.c ./src/parser/parser.c ./src/utils/ft_splite.c ./src/utils/ft_strjoin.c \
	./src/utils/ft_strlen.c ./src/init/fd_utils.c ./src/init/init_shell.c \
	./src/exec/executer.c ./src/init/init_builtins_func.c \
	./src/builtins/ft_cd.c ./src/builtins/ft_echo.c ./src/builtins/ft_exit.c ./src/builtins/ft_pwd.c
OBJ = $(SRC:.c=.o)
EXEC = minishell

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) -lreadline $(OBJ) -o $(EXEC)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(EXEC)

re: fclean all
