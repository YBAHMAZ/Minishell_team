/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_child.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 18:22:16 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/20 12:47:01 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	first_chek(t_command *cmd, t_expand *exp, t_command *cmds)
{
	struct stat	path_stat;

	if (stat(cmd->new_arg[0], &path_stat) == 0)
	{
		if (S_ISDIR(path_stat.st_mode))
		{
			ft_print_error_command('b', cmd->new_arg[0], " Is a directory");
			free_command_list(&cmds, exp);
			cleanup_heredocs(exp->shell);
			ft_free_expand(exp);
			(rl_clear_history(), exit(126));
		}
	}
	if (access(cmd->new_arg[0], F_OK) == 0
		&& access(cmd->new_arg[0], X_OK) == -1)
	{
		ft_print_error_command('b', cmd->new_arg[0], " Permission denied");
		(free_command_list(&cmds, exp), cleanup_heredocs(exp->shell));
		(ft_free_expand(exp), rl_clear_history(), exit(126));
	}
	ft_print_error_command('b', cmd->new_arg[0],
		ft_check_error_execve(cmd->new_arg[0]));
	(free_command_list(&cmds, exp), cleanup_heredocs(exp->shell),
		ft_free_expand(exp), rl_clear_history(), exit(127));
}

void	chek_full_path(t_command *cmd, t_expand *exp, t_command *cmds)
{
	struct stat	path_stat;

	if (cmd->new_arg[0][0] == '.')
		first_chek(cmd, exp, cmds);
	if (stat(cmd->new_arg[0], &path_stat) == 0)
	{
		if (S_ISDIR(path_stat.st_mode))
		{
			ft_print_error_command('b', cmd->new_arg[0], " Is a directory");
			free_command_list(&cmds, exp);
			cleanup_heredocs(exp->shell);
			ft_free_expand(exp);
			if (cmd->new_arg[0][0] == '.' || cmd->new_arg[0][0] != '/')
				(rl_clear_history(), exit(127));
			(rl_clear_history(), exit(126));
		}
	}
	else
	{
		ft_print_error_command('b', cmd->new_arg[0],
			ft_check_error_execve(cmd->new_arg[0]));
		free_command_list(&cmds, exp);
		cleanup_heredocs(exp->shell);
		(ft_free_expand(exp), rl_clear_history(), exit(127));
	}
}

static void	exec_builtin_or_command(
	t_command *cmd,
	t_expand *exp,
	t_command *cmds)
{
	int	i;

	if (ft_is_builtins(cmd, exp->builtins))
	{
		i = exp->shell->exit_status;
		(handle_builtins(cmd, exp, cmds),
			free_command_list(&cmds, exp));
		(cleanup_heredocs(exp->shell), ft_free_expand(exp));
		(rl_clear_history(), exit(i));
	}
	if (!cmd->new_arg || cmd->new_arg[0] == NULL)
	{
		free_command_list(&cmds, exp);
		(cleanup_heredocs(exp->shell), ft_free_expand(exp));
		(rl_clear_history(), exit(0));
	}
	if (cmd->full_path == NULL)
		chek_full_path(cmd, exp, cmds);
	execve(cmd->full_path, cmd->new_arg, exp->shell->env);
	ft_print_error_command('c', cmd->new_arg[0],
		ft_check_error_execve(cmd->new_arg[0]));
	free_command_list(&cmds, exp);
	cleanup_heredocs(exp->shell);
	ft_free_expand(exp);
	(rl_clear_history(), exit(127));
}

void	execute_child(
	t_command *cmd,
	t_expand *exp,
	t_command *cmds)
{
	int	save_return_redirection;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (!exp->shell->env)
		return ;
	setup_pipe_io(cmd, exp);
	save_return_redirection = handle_redirections(cmd, exp);
	if (save_return_redirection == 0 || save_return_redirection == 1)
	{
		free_command_list(&cmds, exp);
		cleanup_heredocs(exp->shell);
		ft_free_expand(exp);
		rl_clear_history();
		exit(save_return_redirection);
	}
	exec_builtin_or_command(cmd, exp, cmds);
}
