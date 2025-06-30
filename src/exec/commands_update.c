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

static int	try_fix_relative_path(t_command *cmd, char **paths)
{
	char	*tmp;
	char	*old;

	tmp = ft_strjoin("./", cmd->new_arg[0]);
	if (!tmp)
		return (0);
	if (access(tmp, F_OK) == 0 && !paths)
	{
		old = cmd->new_arg[0];
		cmd->new_arg[0] = tmp;
		free(old);
	}
	else
		free(tmp);
	return (1);
}

int	handle_command_args(t_command *cmd, char **args, char **paths)
{
	if (!args || !args[0])
		return (1);
	cmd->new_arg = create_argv_array(args);
	if (!cmd->new_arg)
		return (0);
	cmd->full_path = find_command_path(cmd->new_arg[0], paths);
	if (!cmd->full_path && !ft_strchr(cmd->new_arg[0], '/'))
	{
		if (cmd->new_arg[0] && !(cmd->new_arg[0][0] == '\0'))
		{
			if (!try_fix_relative_path(cmd, paths))
				return (0);
		}
	}
	return (1);
}

int	update_commands(t_command *cmds, t_shell *shell,
		t_init_builtins *builtins)
{
	t_command	*tmp;

	(void)builtins;
	tmp = cmds;
	while (tmp)
	{
		if (tmp->full_path)
			free(tmp->full_path);
		if (!handle_command_args(tmp, tmp->args, shell->path))
			return (0);
		tmp = tmp->next;
	}
	return (1);
}
