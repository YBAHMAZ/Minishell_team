/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:35:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/22 14:50:53 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

extern int g_signal;

void print_command(t_command *cmd)
{
    int i = 0;
    while (cmd)
    {
        printf(" - Command:\n");
		i = 0;
        while (cmd->args && cmd->args[i])
        {
			if (cmd->args[i][0] == '\0')
				printf("is it\n");
            printf("  args[%d]: %s\n", i, cmd->args[i]);
            i++;
        }
		i = 0;
		printf(" - New Command: \n");
		while (cmd->new_arg && cmd->new_arg[i])
        {
            printf("  args[%d]: %s\n", i, cmd->new_arg[i]);
            i++;
        }
		printf(" - Expand: \n");
		i = 0;
		while (cmd->str_spec && cmd->str_spec[i])
        {
            printf("  args[%d]: %s\n", i, cmd->str_spec[i]);
            i++;
        }
		t_redir *r = cmd->redirs;
        while (r)
        {
            printf("  redir: type=%d, file=%s\n", r->type, r->file);
            r = r->next;
        }
        cmd = cmd->next;
    }
}

int	init_all(t_expand **exp, t_init_builtins **builtins, char **envp)
{
	*exp = malloc(sizeof(t_expand));
	
	if (!(*exp))
		return (0);
	if (!init_expand(envp, *exp))
		return (free(*exp), 0);
	init_shell((*exp)->shell, (*exp)->env);
	ft_init_builtins(builtins);
	return (1);
}

int	function_parsing(char *input, t_shell *shell)
{
	if (!ft_check_error(input))
	{
		shell->exit_status = 2;
		return 0;
	}
	if (!ft_is_separated(input))
	{
		input = ft_update_input(input);
		if (!input)
			return 0;
	}

	return 1;
}

int ft_check_herdoc(t_command *cmds)
{
	int i = 0;
	// t_redir	*redir;

	while (cmds)
	{
		i = 0;
		t_redir *r = cmds->redirs;
        while (r)
        {
			if(cmds->redirs->type == REDIR_HEREDOC)
			{
				i++;
			}
            r = r->next;
        }
		if (i >= 17)
		{
			printf("has exited\n");
			return 0;
		}
		cmds = cmds->next;
	}
	return 1;
}

int	function_execute(t_command *cmds, t_init_builtins *builtins, t_expand *exp)
{
	update_commands(cmds, exp->shell, builtins);
	// print_command(cmds);
	if (!ft_check_herdoc(cmds))
	{
		free_command_list(cmds);
		ft_free_expand(exp);
		free_builtins(builtins);
		return 2;
	}
	execute(cmds, builtins, exp);
	return 1;
}


void	handle_input_loop(t_expand *exp, t_init_builtins *builtins)
{
	char		*input;
	char		*prompt;
	t_command	*cmds;

	while (1)
	{
		prompt = build_prompt(exp->shell->cwd);
		g_signal = -1;
		input = readline(prompt);
		g_signal = 1;
		free(prompt);
		if (!input)
		{
			write(1, "\n", 1);
			break;
		}
		if (input[0] == '\0')
			{ free(input); continue; }
		add_history(input);
		if (!function_parsing(input, exp->shell))
			continue;
		if (!ft_main_parsing(input, &cmds, exp))
			{ free(input); continue; }
		free_old_shell(exp->shell);
		update_shell(exp->shell, exp->env);
		if (function_execute(cmds, builtins, exp) == 2)
		{
			free(input);
			exit(2);
		}
		free_command_list(cmds);
		free(input);
	}
}

void	clean_exit(t_init_builtins *builtins, t_expand *exp)
{
	clear_history();
	free_builtins(builtins);
	// free_shell(shell);
	ft_free_expand(exp);
}
