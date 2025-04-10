NAME = minishell

FLAG = -Wextra -Wall -Werror -fsanitize=address -g

SRC = \
	ft_strstr.c \
	ft_strdup.c \
	ft_split.c \
	ft_strlen.c \
	ft_strjoin.c \
	ft_lstadd_back.c \
	ft_lstnew.c \
	ft_lstclear.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): main.c $(OBJ)
	cc $(FLAG) $^ -o $@

%.o: %.c minishell.h
	cc $(FLAG) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re : fclean all