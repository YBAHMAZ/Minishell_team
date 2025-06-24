/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_update.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:19:35 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/12 23:42:21 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	**create_argv_array(char **src)
{
	int		i;
	int		len;
	char	**argv;
	int		j;

	len = lent_of_list(src);
	argv = malloc((len + 1) * sizeof(char *));
	if (!argv)
		return (NULL);
	j = 0;
	i = 0;
	while (src[j])
	{
		if (src[j][0] != -1)
		{
			argv[i] = ft_strdup(src[j]);
			i++;
		}
		j++;
		if (i == len)
			break ;
	}
	argv[len] = NULL;
	return (argv);
}

char	*find_command_path(char *cmd_name, char **paths)
{
	char	*full_path;
	int		i;

	i = 0;
	if (!cmd_name || !cmd_name[0])
		return (NULL);
	if (cmd_name[0] == '.' || cmd_name[0] == '/')
		return (NULL);
	while (paths && paths[i])
	{
		full_path = ft_strjoin_update_commands(paths[i], cmd_name);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		free(full_path);
		i++;
	}
	return (NULL);
}

void	handle_command_args(t_command *cmd, char **args, char **paths)
{
	struct stat	st;

	if (!args || !args[0])
		return ;
	cmd->new_arg = create_argv_array(args);
	if (cmd->new_arg[0]
		&& access(cmd->new_arg[0], X_OK) == 0
		&& stat(cmd->new_arg[0], &st) == 0
		&& S_ISREG(st.st_mode))
		cmd->full_path = ft_strdup(cmd->new_arg[0]);
	else if (cmd->new_arg[0] && ft_strcmp(cmd->new_arg[0], ".."))
		cmd->full_path = ft_strdup("..");
	else
		cmd->full_path = find_command_path(cmd->new_arg[0], paths);
}

void	update_commands(t_command *cmds, t_shell *shell,
		t_init_builtins *builtins)
{
	t_command	*tmp;

	(void)builtins;
	tmp = cmds;
	while (tmp)
	{
		if (tmp->full_path)
			free(tmp->full_path);
		handle_command_args(tmp, tmp->args, shell->path);
		tmp = tmp->next;
	}
}
