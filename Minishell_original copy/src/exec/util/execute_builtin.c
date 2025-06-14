/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_builtin.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:23:16 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/14 16:15:06 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

int	check_redirect_error_singel_bil(t_command *cmd)
{
	if (cmd->redirs && is_ambiguous_redirect(cmd->redirs->file) && cmd->is_exp)
	{
		printf("ambiguous redirect\n");
		return (127);
	}
	return (0);
}

void	execute_builtin(t_command *cmd,
		t_expand *exp, t_command *cmds)
{
	int	saved_stdin;
	int	saved_stdout;
	int save_return_redirection;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	if (check_redirect_error_singel_bil(cmd) != 1)
	{
		save_return_redirection = handle_redirections(cmd, exp);
		if (save_return_redirection != 0 && save_return_redirection != 1)
			handle_builtins(cmd, exp, cmds);
		else
			exp->shell->exit_status = save_return_redirection;
	}
	else
		exp->shell->exit_status = 1;
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
}
