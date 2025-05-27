/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:35:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/26 20:37:20 by hkhairi          ###   ########.fr       */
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
		exit__status(shell->exit_status, 0);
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




int	func_execute(t_command *cmds, t_init_builtins *builtins, t_expand *exp)
{
	update_commands(cmds, exp->shell, builtins);
	// print_command(cmds);
	if (!ft_check_herdoc(cmds))
	{
		free_command_list(cmds);
		// cleanup_heredocs(exp->shell);
		return 2;
	}
	execute(cmds, builtins, exp);
	// printf("hamza\n");
	// cleanup_heredocs(exp->shell);
	return 1;
}

int	check_return_func(char *input, t_command **cmds, t_expand *exp)
{
	char	*upd_inp;

	upd_inp = NULL;
	if (!ft_check_error(input))
		return (exp->shell->exit_status = 2, exit__status(exp->shell->exit_status, 0), 0);
	if (!ft_is_separated(input))
	{
		upd_inp = ft_update_input(input);
		if (!upd_inp)
			return (0);
		if (!ft_main_parsing(upd_inp, cmds, exp))
			return (free(upd_inp), 0);
		free(upd_inp);
	}
	else
	{
		if (!ft_main_parsing(input, cmds, exp))
			return (free(input), 0);
	}
	return (1);
}


int	next_phase(t_command *cmds, t_expand *exp, t_init_builtins *builtins, char *input)
{
	free_old_shell(exp->shell);
	
	update_shell(exp->shell, exp->env);
	
	if (2 ==func_execute(cmds, builtins, exp))
	{
		free(input);
		return 0;
	}
	free_command_list(cmds);
	free(input);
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
		exp->shell->exit_status = exit__status(0, 1);
		g_signal = 1;
		// printf("0 exit statuc [%d]\n", exp->shell->exit_status);
	
		free(prompt);
		if (!input)
		{
			write(1, "exit\n", 5);
			break ;
		}
		if (input[0] == '\0')
		{
			free(input);
			continue ;
		}
		add_history(input);
		// printf("1 exit statuc [%d]\n", exp->shell->exit_status);
		if (!check_return_func(input, &cmds, exp))
			continue ;
		// printf("2 exit statuc [%d]\n", exp->shell->exit_status);
		if (!next_phase(cmds, exp, builtins, input))
			break;
		// printf("3 exit statuc [%d]\n", exp->shell->exit_status);	
	}
}

void	clean_exit(t_init_builtins *builtins, t_expand *exp)
{
	clear_history();
	free_builtins(builtins);
	// free_shell(shell);
	ft_free_expand(exp);
}
