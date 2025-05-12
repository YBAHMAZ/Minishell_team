#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Dummy shell structure
typedef struct s_shell
{
	int dummy;
} t_shell;

// Builtin command structure
typedef struct s_builtin
{
	char *name;
	int (*func)(char **args, t_shell *shell);
	struct s_builtin *next;
} t_builtin;

// Utility functions
int ft_strlen(char *str)
{
	int i = 0;
	while (str[i])
		i++;
	return i;
}

// Minimal echo implementation
int builtin_echo(char **args, t_shell *shell)
{
	(void)shell;
	int i = 1;
	while (args[i])
	{
		write(1, args[i], ft_strlen(args[i]));
		if (args[i + 1])
			write(1, " ", 1);
		i++;
	}
	// write(1, "\n", 1);
	return 0;
}

// Create a new node
t_builtin *ft_lstnew(char *name, int (*func)(char **, t_shell *))
{
	t_builtin *node = malloc(sizeof(t_builtin));
	if (!node)
		return NULL;
	node->name = name;
	node->func = func;
	node->next = NULL;
	return node;
}

// Add node to end of list
void ft_lstadd_back(t_builtin **lst, t_builtin *new)
{
	if (!lst || !new)
		return;
	if (*lst == NULL)
		*lst = new;
	else
	{
		t_builtin *cur = *lst;
		while (cur->next)
			cur = cur->next;
		cur->next = new;
	}
}

// Initialize all builtins
void ft_init_builtins(t_builtin **builtins)
{
	// Add more builtins as you implement them
	ft_lstadd_back(builtins, ft_lstnew("echo", &builtin_echo));
	// ft_lstadd_back(builtins, ft_lstnew("cd", &builtin_cd));
	// ft_lstadd_back(builtins, ft_lstnew("pwd", &builtin_pwd));
	// ...
}

// Testing the setup
int main(void)
{
	t_builtin *builtins = NULL;
	ft_init_builtins(&builtins);

	// Print all builtins
	t_builtin *cur = builtins;
	while (cur)
	{
		printf("Command: %s\n", cur->name);
		cur = cur->next;
	}

	// Example test
	char *args[] = {"echo", "Hello,", "world!", NULL};
	t_shell shell;
	builtins->func(args, &shell);  // call echo

	return 0;
}
