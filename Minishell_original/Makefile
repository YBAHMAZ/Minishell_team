# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/11 19:19:02 by hkhairi           #+#    #+#              #
<<<<<<< HEAD
#    Updated: 2025/05/19 17:52:40 by hkhairi          ###   ########.fr        #
=======
#    Updated: 2025/05/19 18:24:38 by ybahmaz          ###   ########.fr        #
>>>>>>> b9b11116b08dcc8769442eef51c5cab38919fbc6
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -I. -fsanitize=address -g #-Wall -Wextra -Werror 

SRC_MAIN = ./src/main/main.c layout.c 
SRC_BUILTINS = ./src/builtins/ft_cd.c  ./src/builtins/ft_echo.c   ./src/builtins/ft_exit.c   ./src/builtins/ft_handel.c  ./src/builtins/ft_pwd.c ./src/builtins/ft_env.c 
SRC_EXEC = ./src/exec/check_builtins.c  ./src/exec/commands_update.c  ./src/exec/executer.c    ./src/exec/heredoc.c   ./src/exec/redirections.c
SRC_FREE = ./src/free_minishell/free_minishell.c
SRC_INIT = ./src/init/init_shell.c ./src/init/init_builtins_func.c ./src/init/init_expand.c
SRC_PARSING = 	./src/Parsing/main_parsing.c 	./src/Parsing/ft_check_error.c \
			src/Parsing/ft_lstclear.c src/Parsing/ft_free_array.c src/Parsing/ft_is_separated.c \
			src/Parsing/ft_valid_cmd.c src/Parsing/ft_extract_key_value.c \
			src/Parsing/ft_expanding.c src/Parsing/ft_replace_it.c src/Parsing/ft_count_expand_len.c src/Parsing/ft_readline.c \
			src/Parsing/ft_built_export.c src/Parsing/ft_built_unset.c src/Parsing/ft_is_digit_alpha.c
SRC_PROMPT = ./src/prompt/prompt.c
SRC_SIGNALS = ./src/signals/handel_ctl_c.c
SRC_UTILS = ./src/utils/ft_lstadd_back.c  ./src/utils/ft_lstnew.c  ./src/utils/ft_split_advance.c  ./src/utils/ft_strcmp.c  ./src/utils/ft_strdup.c  \
			./src/utils/ft_strjoin.c  ./src/utils/ft_strlen.c  ./src/utils/ft_strndup.c  ./src/utils/ft_strstr.c \
			./src/utils/ft_print_error.c ./src/utils/ft_itoa.c ./src/utils/ft_strchr.c ./src/utils/ft_strrchr.c \
			./src/utils/update_cwd.c 

HEADER_FILE = minishell.h

SRC = $(SRC_MAIN) $(SRC_SIGNALS) $(SRC_BUILTINS) $(SRC_EXEC) $(SRC_FREE) $(SRC_INIT) $(SRC_PARSING) $(SRC_PROMPT) $(SRC_UTILS) 

OBJ = $(SRC:.c=.o)
EXEC = minishell

all: $(EXEC)

$(EXEC): $(OBJ) 
	$(CC) $(CFLAGS) -lreadline $(OBJ) -o $(EXEC) 

%.o: %.c $(HEADER_FILE)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(EXEC)

re: fclean all
