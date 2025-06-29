/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_child_help.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 17:36:49 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/29 18:13:41 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	setup_pipe_io(t_command *cmd, t_expand *exp)
{
	if (exp->shell->prev_pipe_read != -1)
	{
		dup2(exp->shell->prev_pipe_read, STDIN_FILENO);
		close(exp->shell->prev_pipe_read);
		exp->shell->prev_pipe_read = -1;
	}
	if (cmd->next)
	{
		close(cmd->pipe[0]);
		dup2(cmd->pipe[1], STDOUT_FILENO);
		close(cmd->pipe[1]);
	}
}

/*

void	print_error_child(char *str, int *i)
{
	if (access(str, X_OK) == 0
		&& access(str, F_OK) == 0)
	{
		write(1, "1", 1);
		*i = 0;
		return ;
	}
	ft_print_error_command('c', str,
		ft_check_error_execve(str));
	*i = 127;
}

*/
void	print_error_child(char *str, int *i)
{
	struct stat	st;

	if (access(str, X_OK) == 0
		&& stat(str, &st) == 0
		&& S_ISREG(st.st_mode))
	{
		*i = 0;
		return ;
	}
	ft_print_error_command('c', str,
		ft_check_error_execve(str));
	*i = 127;
}
