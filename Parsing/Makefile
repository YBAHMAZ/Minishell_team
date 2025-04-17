NAME = minishell

FLAG = -Wextra -Wall -Werror# -fsanitize=address -g

SRC = \
	main_parsing.c \
	ft_check_error.c \
	ft_strstr.c \
	ft_strdup.c \
	ft_strndup.c \
	ft_strcmp.c \
	ft_split.c \
	ft_split_input.c \
	ft_strlen.c \
	ft_strjoin.c \
	ft_lstadd_back.c \
	ft_lstnew.c \
	ft_lstclear.c \
	ft_print_error.c \
	ft_free_array.c \
	ft_update_inp.c \
	ft_valid_cmd.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	cc $(FLAG)  $^ -o $@

%.o: %.c minishell.h
	cc $(FLAG) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re : fclean all