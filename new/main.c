/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:16:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 11:45:34 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

void free_redirections(t_redir *redir)
{
    t_redir *tmp;

    while (redir)
    {
        tmp = redir->next;
        if (redir->file)
            free(redir->file);
        free(redir);
        redir = tmp;
    }
}

void free_array(char **arr)
{
    int i = 0;

    if (!arr)
        return;

    while (arr[i])
    {
        free(arr[i]);
        i++;
    }
    free(arr);
}

void free_commands(t_command *cmd)
{
    t_command *tmp;

    while (cmd)
    {
        tmp = cmd->next;

        // free args
        free_array(cmd->args);

        // free redirections
        free_redirections(cmd->redirs);

        // free command struct
        free(cmd);

        cmd = tmp;
    }
}



void	handle_signal(int sig)
{
	if (sig == SIGINT)
	{
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
}

void print_command(t_command *cmd)
{
    int i = 0;
    while (cmd)
    {
        printf(" - Command:\n");
        while (cmd->args && cmd->args[i])
        {
            printf("  args[%d]: %s\n", i, cmd->args[i]);
            i++;
        }

        t_redir *r = cmd->redirs;
        while (r)
        {
            printf("  redir: type=%d, file=%s\n", r->type, r->file);
            r = r->next;
        }

        cmd = cmd->next;
        i = 0;
    }
}

// int	ft_strcmp(char *s1, char *s2, size_t n)
// {
// 	size_t	i;

// 	i = 0;
// 	while ((s1[i] || s2[i]) && i < n)
// 	{
// 		if (s1[i] != s2[i])
// 			return (1);
// 		i++;
// 	}
// 	return (0);
// }

void free_list_cmd(char **cmd)
{
    int i = 0;
    while (cmd[i])
    {
        free(cmd[i]);
        i++;
    }
    free(cmd);
}
//------------------------------------- init shell ------------------
// char *get_key(char *str)
// {
// 	int i = 0;
// 	while (str[i] && str[i] != '=')
// 		i++;
// 	char *new_str = (char *)malloc(sizeof(char) * (i + 1));
// 	i = 0;
// 	while (str[i] && str[i] != '=')
// 	{
// 		new_str[i] = str[i];
// 		i++;
// 	}
// 	new_str[i] = '\0';
// 	return (new_str);
// }

// char *get_value(char *str)
// {
// 	int i = 0;
// 	while (str[i] && str[i] != '=')
// 		i++;
// 	if (!str[i])
// 		return strdup("");
// 	i++;
// 	int len = ft_strlen(str + i);
// 	char *new_str = malloc(len + 1);
// 	if (!new_str)
// 		return NULL;
// 	strcpy(new_str, str + i);
// 	return new_str;
// }

// t_env *creat_node(char *key, char *value)
// {
// 	t_env *node = malloc(sizeof(t_env));
// 	if (!node)
// 		return NULL;
// 	node->key = key;
// 	node->value = value;
// 	node->next = NULL;
// 	node->prev = NULL;
// 	return node;
// }

// void append_node(t_env **head, char *key, char *value)
// {
// 	t_env *new = creat_node(key, value);
// 	if (!*head)
// 	{
// 		*head = new;
// 		return;
// 	}
// 	t_env *tmp = *head;
// 	while (tmp->next)
// 		tmp = tmp->next;
// 	tmp->next = new;
// 	new->prev = tmp;
// }

char *ft_strdup3(char *str)
{
	int lent1 = ft_strlen(str);
	int i = 0;
	char *new = (char *)malloc(sizeof(char) * (lent1 + 1));
	while (str[i])
	{
		new[i] = str[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

int	main(int argc, char **argv, char **envp)
{
	char			*input;
	t_init_builtins	*builtins = NULL;
	t_command		*cmds;
	struct sigaction	sa;
	
	(void)argc;
	(void)argv;

	sa.sa_handler = handle_signal;
	sa.sa_flags = SA_RESTART;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
	
	t_shell	shell;
	// shell.env = NULL;
	// int i = 0;
	// while (envp[i])
	// {
	// 	append_node(&shell.env, get_key(envp[i]), get_value(envp[i]));
	// 	i++;
	// }
	
	// t_env *tmp = shell.env;
	// while (tmp)
	// {
		// 	printf("key: %s, value: %s\n", tmp->key, tmp->value);
		// 	tmp = tmp->next;
		// }
		
		// filling linked list (env variable)
	t_env		*env_var;
	int	i;
	
	env_var = NULL;
	i = 0;
	while(envp[i])
	{
		if (!ft_lstadd_back_env(&env_var, ft_lstnew_env(envp[i])))
			return (ft_lstclear_env(&env_var), 1);
		i++;
	}
		
	init_shell(&shell, env_var);
	ft_init_builtins(&builtins);

	while (1)
	{
		char *prompt = build_prompt();
		input = readline(prompt);
		free(prompt);
		// input = ft_strdup3("ls | wc -l > hamza");
		if (!input)
			break;
		if (input[0] == '\0')
		{
			free(input);
			continue;
		}
		add_history(input);
		if (!ft_check_error(input))
			continue;
		// if (!ft_is_token_valid(input))
		// 	continue;
		if (!ft_is_separated(input))
		{
			input = ft_update_input(input);
			if (!input)
				continue;
			printf("\nAfter separated : [%s]\n\n", input);
		}
		// cmds = parse_input(input, &shell);

		if (!ft_main_parsing(input, &cmds, env_var))
		{
			free(input);
			continue;
		}

		update_commands(cmds, &shell, builtins);
		
		
		// printf("home !\n");
		// print_command(cmds);
		execute(&shell, cmds, builtins, env_var);
		free_old_shell(&shell);
		update_shell(&shell, env_var);
		free_command_list(cmds);
		free(input);
		// break;
	}
	
	clear_history();
	free_builtins(builtins);
	free_shell(&shell);
	ft_lstclear_env(&env_var);

	return (0);
}
















// int main(int argc, char **argv, char **envp)
// {
//     (void)argc;
//     (void)argv;
//     char *input;
//     t_shell shell;
// 	t_init_builtins *builtins = NULL;
//     t_command *cmds;

//     // setup signal for Ctrl + C
//     struct sigaction sa;
//     sa.sa_handler = handle_signal;
//     sa.sa_flags = SA_RESTART;
//     sigemptyset(&sa.sa_mask);
//     sigaction(SIGINT, &sa, NULL);
//     signal(SIGQUIT, SIG_IGN);
    
//     // ignore Ctrl + \
//     signal(SIGQUIT, SIG_IGN);

//     init_shell(&shell, envp);
//     ft_init_builtins(&builtins);

//     while (1)
//     {
//         char *prompt = build_prompt();
//         input = readline(prompt);
//         free(prompt);

//         if (!input)
//             break;
//         if (input[0] == '\0')
//         {
//             free(input);
//             continue;
//         }

//         add_history(input);
        
//         cmds = parse_input(input, &shell);

//         if (!cmds)
//         {
//             free(input);
//             continue;
//         }

//         update_commands(cmds, &shell);
//         // print_command(cmds);
//         // int index = check_if_builtins(cmds, cmd_builtins);
//         // if (-1 != index)
//         // {
//         //     printf("~> %s\n", cmd_builtins.cmd[index]);
//         //     continue;
//         // }
//         // printf("hello \n");
//         execute(&shell, cmds, cmd_builtins);
//         free_commands(cmds);
//         free(input);
//     }

//     return 0;
// }









// int main(int argc, char **argv, char **envp)
// {
//     (void)argc;
//     (void)argv;
//     char *input;
//     t_shell shell;
//     t_command *cmds;
//     struct sigaction	sa;
// 	sa.sa_handler = handle_signal;
//     sa.sa_flags = 0;
//     sigemptyset(&sa.sa_mask);

//     init_shell(&shell, envp);
//     // int i = 0;
//     while (1)
//     {
        
//         if (sigaction(SIGINT, &sa, NULL) == -1)
//             perror("sigaction failed");
//             // continue;
//         else
//             printf("Error : sigaction failde !\n");
//         while (1) 
//             pause();
//         char *prompt = build_prompt();
// 		input = readline(prompt);
//         if (!input)
//             break;

//         if (input[0] == '\0')
//         {
//             free(input);
//             continue;
//         }

//         add_history(input);
//         cmds = parse_input(input, &shell);

//         if (!cmds)
//         {
//             free(input);
//             continue;
//         }
//         update_commands(cmds, &shell);
//         // print_command(cmds);
//         // 👇 تأكد من وجود args قبل التنفيذ
//         // if (cmds->args && cmds->args[0])
//         // {
//             execute(&shell, cmds);
//         // }

//         // ⚠️ لازم تمسح cmds بعد الاستخدام (free_commands)
//         free_commands(cmds);

//         free(input);
//         // i++;
//     }

//     // cleanup_shell(&shell);
//     return 0;
// }





// int main(int argc, char **argv, char **envp)
// {
//     (void)argc;
//     (void)argv;
//     char *input;
//     t_shell shell;
//     t_command *cmds;

//     init_shell(&shell, envp);

//     while (1)
//     {
//         input = readline("minishell> ");
//         if (!input)
//             break;

//         if (input[0] == '\0')
//         {
//             free(input);
//             continue;
//         }

//         add_history(input);

//         cmds = parse_input(input, &shell);
//         // print_command(cmds);

//         // ⚠️ لازم تمسح cmds بعد الاستخدام (free_commands)
//         free(input);
//     }

//     // cleanup_shell(&shell);
//     return 0;
// }


/*
#include "./src/lexer/lexer.h"
#include "./src/parser/parser.h"
#include "./src/exec/executor.h"
#include "./src/utils/utils.h"
*/

// int main(void)
// {
//     char *input = "echo Hello | ls -l > output.txt";
//     t_token *tokens = lexer(input);
//     t_command *commands = parser(tokens);


//     t_command *tmp = commands;
//     while (tmp)
//     {
//         printf("Command: ");
//         for (int i = 0; tmp->args[i] != NULL; i++)
//             printf("%s ", tmp->args[i]);
//         printf("\n");
//         tmp = tmp->next;
//     }

//     return 0;
// }
