/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 16:22:17 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 11:41:49 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*ft_getenv(t_env *env, char *str)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, str))
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

int	init_shell(t_shell *shell, t_env *env)
{
	char	*path_value;

	shell->stop_heredoc = 0;
	shell->cwd = NULL;
	shell->saved_stdin = -1;
	shell->saved_stdout = -1;
	update_cwd(shell, env);
	shell->env = str_envp(env);
	if (shell->env == NULL)
		return (0);
	shell->exit_status = 0;
	exit__status(shell->exit_status, 0);
	shell->heredoc_count = 0;
	shell->pid = NULL;
	shell->heredoc_files = NULL;
	shell->prev_pipe_read = -1;
	path_value = ft_getenv(env, "PATH");
	if (path_value)
		shell->path = ft_split(path_value, ":");
	return (1);
}

void	free_old_shell(t_shell *shell)
{
	ft_free_array(shell->env);
	shell->env = NULL;
	ft_free_array(shell->path);
	shell->path = NULL;
	free(shell->pid);
	shell->pid = NULL;
}

void	update_shell(t_shell *shell, t_env *env)
{
	char	*path_value;

	shell->stop_heredoc = 0;
	shell->pid = NULL;
	shell->prev_pipe_read = -1;
	shell->env = str_envp(env);
	path_value = ft_getenv(env, "PATH");
	if (path_value)
		shell->path = ft_split(path_value, ":");
	else
		shell->path = NULL;
}
