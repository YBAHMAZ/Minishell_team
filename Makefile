CC = cc
CFLAGS = -Wall -Wextra -Werror #-g -fsanitize=address

SRC_MAIN = ./src/main/main.c ./src/main/ft_utils_main.c layout.c

SRC_BUILTINS =	\
		./src/builtins/ft_cd.c \
		./src/builtins/ft_echo.c \
		./src/builtins/ft_exit.c \
		./src/builtins/ft_pwd.c \
		./src/builtins/ft_env.c \
		./src/builtins/add_variables_in_env.c \
		./src/builtins/ft_built_export.c \
		./src/builtins/ft_built_unset.c

SRC_EXEC =	\
		./src/exec/check_builtins.c  \
		./src/exec/commands_update.c  \
		./src/exec/executer.c \
		./src/exec/heredoc.c \
		./src/exec/redirections.c\
		./src/exec/util/prepare_all_heredocs.c\
		./src/exec/util/wait_process.c \
		./src/exec/util/execute_child.c	\
		./src/exec/util/execute_builtin.c\
		./src/exec/util/redirections_help.c	\
		./src/exec/util/heredoc_help.c \
		./src/exec/util/commands_update_help.c \
		./src/exec/util/execute_help.c \
		./src/exec/util/execute_heredoc_fork.c \
		./src/exec/util/execute_child_help.c \
		./src/exec/util/failed_execute.c \
		./src/exec/util/find_command_path.c 

SRC_FREE = ./src/free_minishell/free_minishell.c \
		./src/free_minishell/free_command.c

SRC_INIT =	\
		./src/init/init_shell.c \
		./src/init/init_builtins_func.c \
		./src/init/init_expand.c

SRC_PARSING =	\
		./src/Parsing/main_parsing.c \
		./src/Parsing/ft_initial_cmd_members.c \
		./src/Parsing/ft_check_error.c \
		./src/Parsing/ft_get_env_value.c \
		./src/Parsing/ft_free_array.c \
		./src/Parsing/ft_is_separated.c \
		./src/Parsing/ft_update_args.c \
		./src/Parsing/ft_valid_cmd.c \
		./src/Parsing/ft_extract_key_value.c \
		./src/Parsing/ft_token_quote_pipe.c \
		./src/Parsing/ft_expanding.c \
		./src/Parsing/ft_check_env_var.c \
		./src/Parsing/ft_replace_it.c \
		./src/Parsing/ft_count_expand_len.c \
		./src/Parsing/get_env_value_len.c \
		./src/Parsing/ft_is_digit_alpha.c \
		./src/Parsing/ft_realloc_args.c \
		./src/Parsing/ft_update_input.c \
		./src/Parsing/ft_update_input_len.c

SRC_PROMPT = ./src/prompt/prompt.c

SRC_SIGNALS = ./src/signals/handel_ctl_c.c

SRC_UTILS =	\
		./src/utils/ft_lstadd_back.c \
		./src/utils/ft_lstnew.c \
		./src/utils/ft_split_advance.c \
		./src/utils/ft_strcmp.c \
		./src/utils/ft_strdup.c \
		./src/utils/ft_strjoin.c \
		./src/utils/ft_strlen.c \
		./src/utils/ft_print_error.c \
		./src/utils/ft_itoa.c \
		./src/utils/ft_strchr.c \
		./src/utils/ft_strrchr.c \
		./src/utils/update_cwd.c \
		./src/utils/check_is_seperate.c \
		./src/utils/ft_strtoll.c \
		./src/utils/str_envp.c \
		./src/utils/update_pwd.c

HEADER_FILE = minishell.h

SRC = $(SRC_MAIN) $(SRC_SIGNALS) $(SRC_BUILTINS) $(SRC_EXEC) $(SRC_FREE) $(SRC_INIT) $(SRC_PARSING) $(SRC_PROMPT) $(SRC_UTILS) 

OBJ = $(SRC:.c=.o)
NAME = minishell

all: $(NAME)

$(NAME): $(OBJ) 
	$(CC) $(CFLAGS) -lreadline $(OBJ) -o $(NAME) 

%.o: %.c $(HEADER_FILE)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: clean