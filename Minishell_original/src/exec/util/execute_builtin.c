/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_builtin.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:23:16 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/19 18:27:45 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

int	check_redirect_error_singel_bil(t_command *cmd)
{
	if (cmd->redirs && cmd->redirs->is_aimbeg)
	{
		printf("ambiguous redirect\n");
		return (1);
	}
	return (0);
}

void	execute_builtin(t_command *cmd,
		t_expand *exp, t_command *cmds)
{
	int	save_return_redirection;

	exp->shell->saved_stdin = dup(STDIN_FILENO);
	exp->shell->saved_stdout = dup(STDOUT_FILENO);
	save_return_redirection = handle_redirections(cmd, exp);
	if (save_return_redirection != 0 && save_return_redirection != 1)
		handle_builtins(cmd, exp, cmds);
	else
		exp->shell->exit_status = save_return_redirection;
	dup2(exp->shell->saved_stdin, STDIN_FILENO);
	dup2(exp->shell->saved_stdout, STDOUT_FILENO);
	close(exp->shell->saved_stdin);
	close(exp->shell->saved_stdout);
	exp->shell->saved_stdin = -1;
	exp->shell->saved_stdout = -1;
}
