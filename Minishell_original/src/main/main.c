/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:35:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/19 18:22:51 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void print_command(t_command *cmd)
{
    int i = 0;
    while (cmd)
    {
        printf(" - Command:\n");
		i = 0;
        while (cmd->args && cmd->args[i])
        {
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

int	init_all(t_expand **exp, t_shell *shell, t_init_builtins **builtins, char **envp)
{
	*exp = malloc(sizeof(t_expand));
	if (!(*exp))
		return (0);
	if (!init_expand(envp, *exp))
		return (free(exp), 0);
	init_shell(shell, (*exp)->env);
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

void	function_execute(t_command *cmds, t_shell *shell, t_init_builtins *builtins, t_expand *exp)
{
	update_commands(cmds, shell, builtins);
	// print_command(cmds);
	execute(shell, cmds, builtins, exp);
}


void	handle_input_loop(t_shell *shell, t_expand *exp, t_init_builtins *builtins)
{
	char		*input;
	char		*prompt;
	t_command	*cmds;

	while (1)
	{
		prompt = build_prompt(shell->cwd);
		input = readline(prompt);
		free(prompt);
		if (!input)
		{
			write(1, "\n", 1);
			break;
		}
		if (input[0] == '\0')
			{ free(input); continue; }
		add_history(input);
		if (!function_parsing(input, shell))
			continue;
		if (!ft_main_parsing(input, &cmds, exp, shell))
			{ free(input); continue; }
		free_old_shell(shell);
		update_shell(shell, exp->env);
		function_execute(cmds, shell, builtins, exp);
		free_command_list(cmds);
		free(input);
	}
}

void	clean_exit(t_shell *shell, t_init_builtins *builtins, t_expand *exp)
{
	clear_history();
	free_builtins(builtins);
	free_shell(shell);
	ft_lstclear_env(&exp->env);
}
