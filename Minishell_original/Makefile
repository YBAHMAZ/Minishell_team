# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/11 19:19:02 by hkhairi           #+#    #+#              #
#    Updated: 2025/05/12 15:48:33 by ybahmaz          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -I. #-fsanitize=address -g #-Wall -Wextra -Werror 
#./src/utils/ft_strjoin.c 
# ./src/utils/ft_strlen.c
# ./src/utils/ft_splite.c 

SRC_BUILTINS = ./src/builtins/ft_cd.c  ./src/builtins/ft_echo.c   ./src/builtins/ft_exit.c   ./src/builtins/ft_handel.c  ./src/builtins/ft_pwd.c 
SRC_EXEC = ./src/exec/check_builtins.c  ./src/exec/commands_update.c  ./src/exec/executer.c    ./src/exec/heredoc.c   ./src/exec/redirections.c
SRC_FREE = ./src/free_minishell/free_minishell.c
SRC_INIT = ./src/init/fd_utils.c ./src/init/init_shell.c ./src/init/init_builtins_func.c ./src/init/init_expand.c
SRC_PARSING = 	./src/Parsing/main_parsing.c 	./src/Parsing/ft_check_error.c \
				src/Parsing/ft_lstclear.c src/Parsing/ft_free_array.c src/Parsing/ft_is_separated.c \
				src/Parsing/ft_valid_cmd.c src/Parsing/ft_extract_key_value.c \
				src/Parsing/ft_expanding.c src/Parsing/ft_replace_it.c src/Parsing/ft_count_expand_len.c src/Parsing/ft_readline.c \
				src/Parsing/ft_built_export.c src/Parsing/ft_built_unset.c src/Parsing/ft_is_digit_alpha.c
SRC_PROMPT = ./src/prompt/prompt.c
#SRC_SIGNALS = 
SRC_UTILS = ./src/utils/ft_lstadd_back.c  ./src/utils/ft_lstnew.c  ./src/utils/ft_split_advance.c  ./src/utils/ft_strcmp.c  ./src/utils/ft_strdup.c  \
			./src/utils/ft_strjoin.c  ./src/utils/ft_strlen.c  ./src/utils/ft_strndup.c  ./src/utils/ft_strstr.c \
			./src/utils/ft_print_error.c ./src/utils/ft_itoa.c
SRC_MAIN = main.c 

#  ./src/init/fd_utils.c ./src/init/init_shell.c \
# ./src/exec/executer.c ./src/init/init_builtins_func.c  \
# ./src/builtins/ft_cd.c ./src/builtins/ft_echo.c ./src/builtins/ft_exit.c ./src/builtins/ft_pwd.c \
# ./src/builtins/ft_handel.c ./src/prompt/prompt.c ./src/free_minishell/free_minishell.c \
# ./src/Parsing/main_parsing.c \
# ./src/Parsing/ft_check_error.c \
# ./src/Parsing/ft_strstr.c \
# ./src/Parsing/ft_strdup.c \
# ./src/Parsing/ft_strndup.c \	
# ./src/Parsing/ft_strcmp.c \
# ./src/Parsing/ft_split.c \
# ./src/Parsing/ft_strlen.c \
# ./src/Parsing/ft_strjoin.c \
# ./src/Parsing/ft_lstadd_back.c \
# ./src/Parsing/ft_lstnew.c \
# ./src/Parsing/ft_lstclear.c \
# ./src/Parsing/ft_print_error.c \
# ./src/Parsing/ft_free_array.c \
# ./src/Parsing/ft_is_separated.c \
# ./src/Parsing/ft_valid_cmd.c \
# ./src/Parsing/ft_extract_key_value.c \
# ./src/Parsing/ft_expanding.c \
# ./src/Parsing/ft_replace_it.c \
# ./src/Parsing/ft_count_expand_len.c \
# ./src/Parsing/ft_readline.c

HEADER_FILE = minishell.h

SRC = $(SRC_BUILTINS) $(SRC_EXEC) $(SRC_FREE) $(SRC_INIT) $(SRC_PARSING) $(SRC_PROMPT) $(SRC_UTILS) $(SRC_MAIN)

OBJ = $(SRC:.c=.o)
EXEC = minishell

all: $(EXEC)

$(EXEC): $(OBJ) 
	$(CC) $(CFLAGS) $(OBJ) -o $(EXEC) -lreadline

%.o: %.c $(HEADER_FILE)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(EXEC)

re: fclean all
