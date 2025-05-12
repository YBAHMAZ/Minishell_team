/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands_update.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:19:35 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 16:29:16 by hkhairi          ###   ########.fr       */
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

void	update_commands(t_command *cmds, t_shell *glob ,t_init_builtins *builtins)
{
	t_command *tmp = cmds;
	char *full_path = NULL;
	int i = 0;

	while (tmp)
	{
		if (tmp->args && tmp->args[0])
		{
			i = 0;
			while (glob->path[i])
			{
				size_t len = strlen(glob->path[i]) + strlen(tmp->args[0]) + 2;
				full_path = ft_strjoin_update_commands(glob->path[i], tmp->args[0]);
				
				if (access(full_path, X_OK) == 0)
				{
					free(tmp->args[0]);
					tmp->args[0] = full_path;
					break ;
				}
				free(full_path);
				full_path = NULL;
				i++;
			}
		}
		tmp = tmp->next;
	}
}

