/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_command_path.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:19:35 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/30 09:42:48 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

static char	*search_paths(char *cmd_name, char **paths)
{
	char		*full_path;
	char		*result;
	int			i;

	i = 0;
	while (paths && paths[i])
	{
		full_path = ft_strjoin_update_commands(paths[i], cmd_name);
		if (!full_path)
			return (NULL);
		if (access(full_path, F_OK) == 0 && access(full_path, X_OK) == 0)
		{
			result = ft_strdup(full_path);
			free(full_path);
			return (result);
		}
		free(full_path);
		i++;
	}
	return (NULL);
}

static char	*check_dot_slash(char *cmd_name)
{
	struct stat	st;
	char		*helper;
	char		*result;

	result = NULL;
	helper = ft_strjoin("./", cmd_name);
	if (!helper)
		return (NULL);
	if (helper && access(helper, X_OK) == 0
		&& stat(helper, &st) == 0 && S_ISREG(st.st_mode))
	{
		result = ft_strdup(helper);
		if (!result)
			return (free(helper), NULL);
	}
	free(helper);
	return (result);
}

char	*find_command_path(char *cmd_name, char **paths)
{
	struct stat	st;
	char		*result;

	result = NULL;
	if (!cmd_name || !cmd_name[0]
		|| ((cmd_name[0] == '.' || cmd_name[0] == '/') && !cmd_name[1]))
		return (NULL);
	if (!ft_strchr(cmd_name, '/'))
	{
		result = search_paths(cmd_name, paths);
		if (result)
			return (result);
		result = check_dot_slash(cmd_name);
		if (result)
			return (result);
	}
	if (!result && access(cmd_name, X_OK) == 0
		&& stat(cmd_name, &st) == 0 && S_ISREG(st.st_mode))
		result = ft_strdup(cmd_name);
	return (result);
}
