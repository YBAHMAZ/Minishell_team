NAME = minishell

FLAG = -Wextra -Wall -Werror

SRC = \
	Parsing/ft_strstr.c \
	Parsing/ft_strdup.c \
	Parsing/ft_split.c \
	Parsing/ft_strlen.c \
	Parsing/ft_strjoin.c \
	Parsing/ft_lstadd_back.c \
	Parsing/ft_lstnew.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): Parsing/main.c $(OBJ)
	cc $(FLAG) $^ -o $@

%.o: %.c minishell.h
	cc $(FLAG) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re : fclean all