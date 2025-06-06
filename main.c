/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:16:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/05 23:37:41 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "./minishell.h"



// void print_command(t_command *cmd)
// {
// 	int i = 0;
// 	while (cmd)
// 	{
// 		printf(" - Command:\n");
// 		i = 0;
// 		while (cmd->args && cmd->args[i])
// 		{
// 			if (cmd->args[i][0] == '\0')
// 				printf("is it\n");
// 			printf("  args[%d]: %s\n", i, cmd->args[i]);
// 			i++;
// 		}
// 		i = 0;
// 		printf(" - New Command: \n");
// 		while (cmd->new_arg && cmd->new_arg[i])
// 		{
// 			printf("  args[%d]: %s\n", i, cmd->new_arg[i]);
// 			i++;
// 		}
// 		printf(" - Expand: \n");
// 		i = 0;
// 		while (cmd->str_spec && cmd->str_spec[i])
// 		{
// 			printf("  args[%d]: %s\n", i, cmd->str_spec[i]);
// 			i++;
// 		}
// 		t_redir *r = cmd->redirs;
// 		while (r)
// 		{
// 			printf("  redir: type=%d, file=%s\n", r->type, r->file);
// 			r = r->next;
// 		}
// 		cmd = cmd->next;
// 	}
// }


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

char	*build_prompt(void)
{
	char cwd[1024];
	char *prompt;
	char *prefix = "\001\033[0;32m\002┌─[FREE@PALESTINE] - [";
	char *suffix = "]\n└─[$] \001\033[0m\002";
	if (!getcwd(cwd, sizeof(cwd)))
		return (strdup("minishell $ "));
	size_t size = strlen(prefix) + strlen(cwd) + strlen(suffix) + 1;
	prompt = malloc(size);
	if (!prompt)
		return (strdup("minishell $ "));

	strcpy(prompt, prefix);
	strcat(prompt, cwd);
	strcat(prompt, suffix);

	return (prompt);
}

// void free_shell(t_shell *shell)
// {
//     free();
// }

int main(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;
    char *input;
    t_shell shell;
    t_command *cmds;

    init_shell(&shell, envp);
    // int i = 0;
    while (1)
    {
        char *prompt = build_prompt();
		input = readline(prompt);
        if (!input)
            break;

        if (input[0] == '\0')
        {
            free(input);
            continue;
        }

        add_history(input);
        cmds = parse_input(input, &shell);

        if (!cmds)
        {
            free(input);
            continue;
        }
        // update_commands(cmds, &shell);
        print_command(cmds);
        // 👇 تأكد من وجود args قبل التنفيذ
        // if (cmds->args && cmds->args[0])
        // {
            // execute(&shell, cmds);
        // }

        // ⚠️ لازم تمسح cmds بعد الاستخدام (free_commands)
        free_commands(cmds);

        free(input);
        // i++;
    }

    // cleanup_shell(&shell);
    return 0;
}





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
//         for (int i = 0; tmp->content[i] != NULL; i++)
//             printf("%s ", tmp->content[i]);
//         printf("\n");
//         tmp = tmp->next;
//     }

//     return 0;
// }
