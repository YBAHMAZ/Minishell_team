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

char	*ft_strjoin_update_commands(char *s1, char *s2)
{
	char	*new;
	int		i;
	int		j;

	new = malloc(ft_strlen(s1) + ft_strlen(s2) + 2);
	if (!new)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		new[i] = s1[i];
		i++;
	}
	j = 0;
	new[i] = '/';
	i++;
	while (s2[j])
	{
		new[i + j] = s2[j];
		j++;
	}
	new[i + j] = '\0';
	return (new);
}

int	ft_check_access(const char *full_path)
{
	return (access(full_path, X_OK) == 0);
}

char	*get_valid_command_path(char **paths, char *cmd)
{
	char	*full_path;
	int		i;

	i = 0;
	while (paths && paths[i])
	{
		full_path = ft_strjoin_update_commands(paths[i], cmd);
		if (ft_check_access(full_path))
			return (full_path);
		free(full_path);
		i++;
	}
	return (cmd);
}

int lent_of_list(char **list)
{
    int i = 0;
    while (list && list[i])
        i++;
    return i;
}

void copy_strs_shifted(char **src, char **dest, int start_src, int start_dest)
{
	int i = start_src;
	int j = start_dest;

	while (src && src[i])
	{
		dest[j] = ft_strdup(src[i]);
		i++;
		j++;
	}
	dest[j] = NULL;
}



void	update_commands(t_command *cmds, t_shell *shell,
		t_init_builtins *builtins)
{
	t_command	*tmp;
	char		*full_path;
	char *tmp_str;
	int i;

	tmp = cmds;
	(void)builtins;

	while (tmp)
	{
		// printf("cmd {%s}\n", tmp->args[0]);
		if (tmp->type_spec == 1)
		{
			if (tmp->str_spec && tmp->str_spec[0])
			{
				tmp->new_arg = (char **)malloc((lent_of_list(tmp->str_spec) + 2) * sizeof(char *));
				tmp->new_arg[0] = ft_strdup(tmp->str_spec[0]);
				tmp->new_arg[1] = NULL;
				i = 0;
				while (shell->path &&  shell->path[i])
				{
					full_path = ft_strjoin_update_commands(shell->path[i], tmp->str_spec[0]);
					if (access(full_path, X_OK) == 0)
					{
						tmp->new_arg[1] = full_path;
						break ;
					}
					free(full_path);
					full_path = NULL;
					i++;
				}
				if (!tmp->new_arg[1])
					tmp->new_arg[1] = ft_strdup(tmp->str_spec[0]);
				copy_strs_shifted(tmp->str_spec, tmp->new_arg, 1, 2);
			}
		}
		else
		{
			if (tmp->args && tmp->args[0])
			{
				tmp->new_arg = (char **)malloc((lent_of_list(tmp->args) + 2) * sizeof(char *));
				tmp->new_arg[0] = ft_strdup(tmp->args[0]);
				tmp->new_arg[1] = NULL;
				i = 0;
				while (shell->path && shell->path[i])
				{
					full_path = ft_strjoin_update_commands(shell->path[i], tmp->args[0]);
					
					if (access(full_path, X_OK) == 0)
					{
						// printf("yes\n");
						tmp->new_arg[1] = full_path;
						// printf("cmd 2 {%s}\n", tmp->new_arg[1]);
						break ;
					}
					free(full_path);
					full_path = NULL;
					i++;
				}
				if (!tmp->new_arg[1])
					tmp->new_arg[1] = ft_strdup(tmp->args[0]);
				copy_strs_shifted(tmp->args, tmp->new_arg, 1, 2);
			}
		}
		
		tmp = tmp->next;
	}
}
