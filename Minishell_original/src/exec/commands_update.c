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

int lent_of_list(char **list, int yes)
{
	int count = 0;
	int i = 0;
	if (!list)
		return 0;

	while (list[count])
	{
		if (list[count][0] == '\0' && yes == 1)
			i++;
		count++;
	}
	// printf("len = %d\n", count - i);
	return count - i;
}

char **create_argv_array(char **src, int yes)
{
	int i, len;
	char **argv;

	len = lent_of_list(src, yes);
	argv = malloc((len + 1) * sizeof(char *));
	if (!argv)
		return (NULL);
	// i = 0;
	// int j = 0;
	// while (i < len)
	// {
	// 	if (src[j] && yes == 0)
	// 	{
	// 		printf("yes\n");
	// 		argv[i] = ft_strdup(src[j]);
	// 		i++;
	// 	}
	// 	j++;
	// }

	int j = 0;
	i = 0;
	while (src[j])
	{
		// printf("hello\n");
		// if (yes == 0)
		// {
		// 	if ((src[j][0] == '\'' || src[j][0] == '"') && src[j][2] == '\0')
		// 		argv[i] = ft_strdup(src[j]);
		// 	else
		// 		argv[i] = ft_strdup(src[j]);
		// 	// printf("[%s]\n", argv[i] );
		// 	i++;
		// }
		// else if (src[j][0] != '\0' && yes == 1)
		// {
		// 	argv[i] = ft_strdup(src[j]);
		// 	// printf("[%s]\n", argv[i] );
		// 	i++;
		// }
		if (yes == 0)
		{
			if ((src[j][0] == '\'' || src[j][0] == '"') && src[j][2] == '\0')
				argv[i] = ft_strdup("");
			else
				argv[i] = ft_strdup(src[j]);
			i++;
		}
		else if (src[j][0] != '\0' && yes == 1)
		{
			if ((src[j][0] == '\'' || src[j][0] == '"') && src[j][2] == '\0')
				argv[i] = ft_strdup("");
			else
				argv[i] = ft_strdup(src[j]);
			i++;
		}
		j++;
		if (i == len)
		{
			// printf("yes\n");
			break;
		}
	}


	argv[len] = NULL;
	return (argv);
}


char *find_command_path(char *cmd_name, char **paths)
{
	char *full_path;
	int i = 0;

	if (!cmd_name || cmd_name[0] == '\0')
		return (ft_strdup(cmd_name));
	if (cmd_name[0] == '.' || cmd_name[0] == '/' )
		return ft_strdup(cmd_name);
	while (paths && paths[i])
	{
		full_path = ft_strjoin_update_commands(paths[i], cmd_name);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		free(full_path);
		i++;
	}
	return (ft_strdup(cmd_name));
}


void handle_command_args(t_command *cmd, char **args, char **paths)
{
	
	if (!args || !args[0])
		return;

	cmd->new_arg = create_argv_array(args, cmd->is_exp);
	// int i =0;
	// while (cmd->new_arg[i])
	// {
	// 	printf("[%s]\n", cmd->new_arg[i]);
	// 	i++;
	// }
	cmd->full_path = find_command_path(cmd->new_arg[0], paths);
	// cmd->full_path = ft_strdup("/usr/bin/ls");
}


void update_commands(t_command *cmds, t_shell *shell, t_init_builtins *builtins)
{
	t_command *tmp = cmds;
	(void)builtins;

	while (tmp)
	{
		if (tmp->full_path)
			free(tmp->full_path);
		// if (tmp->new_arg)
		// 	; 
		//if (tmp->type_spec == 1)
		//	handle_command_args(tmp, tmp->str_spec, shell->path);
		//else
		handle_command_args(tmp, tmp->args, shell->path);
		tmp = tmp->next;
	}
}
