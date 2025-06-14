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
	(void)yes;
	int count = 0;
	// int i = 0;
	if (!list)
		return 0;

	while (list[count])
	{
		// if (list[count][0] == 14)
		// 	i++;
		count++;
	}
	// printf("len = %d\n", count);
	return count;
}

char **create_argv_array(char **src, int yes)
{
	int i, len;
	char **argv;

	len = lent_of_list(src, yes);
	argv = malloc((len + 1) * sizeof(char *));
	if (!argv)
		return (NULL);
	int j = 0;
	i = 0;
	while (src[j])
	{
		// if (src[j][0] != '~')
		// {
		argv[i] = ft_strdup(src[j]);
		i++;
		// }
		// else
		// 	printf("yes\n");
		// else if ((src[j][0] == '\'' || src[j][0] == '"') && src[j][2] == '\0')
		// {
		// 	argv[i] = 
		// }
		// if (yes == 0)
		// {
		// 	if ((src[j][0] == '\'' || src[j][0] == '"') && src[j][2] == '\0')
		// 		if (src[j][0] == '\'' )
		// 			argv[i] = ft_strdup("' '");
		// 		else
		// 			argv[i] = ft_strdup("\" \"");
		// 	else
		// 	{
		// 		argv[i] = ft_strdup(src[j]);
		// 	}
		// 	i++;
		// }
		// else if (src[j][0] != '\0' && yes == 1)
		// {
		// 	if ((src[j][0] == '\'' || src[j][0] == '"') && src[j][2] == '\0')
		// 		argv[i] = ft_strdup(" ");
		// 	else
		// 		argv[i] = ft_strdup(src[j]);
		// 	i++;
		// }
		j++;
		if (i == len)
		{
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

	if (!cmd_name)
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

	// cmd->new_arg = create_argv_array(args, cmd->is_exp);
	cmd->new_arg = args;

	cmd->full_path = find_command_path(cmd->new_arg[0], paths);

	// cmd->full_path = ft_strdup("/usr/bin/ls");
}


void update_commands(t_command *cmds, t_shell *shell, t_init_builtins *builtins)
{
	t_command *tmp = cmds;
	(void)builtins;
	static int kk = 0;
	t_redir *tt;
	while (tmp)
	{
		if (tmp->full_path)
			free(tmp->full_path);
		// if (tmp->new_arg)
		// 	; 
		//if (tmp->type_spec == 1)
		//	handle_command_args(tmp, tmp->str_spec, shell->path);
		//else
		tt = tmp->redirs;
		while (tt)
		{
			printf("name file = [%s] ; type = [%d]\n", tt->file, tt->type);
			if (tt->type == REDIR_OUT)
				printf("yes\n");
			tt = tt->next;
		}
		int i = 0;
		char **oo = tmp->args;
		while (oo[i])
		{
			// if (oo[i] == NULL)
			// {
			// 	printf("yes\n");
			// 	break;
			// }
			printf("[%s][%d]\n", oo[i], i);
			i++;
		}
		printf("===> {%d}\n", i);
		handle_command_args(tmp, tmp->args, shell->path);
		// int i = 0;
		tmp = tmp->next;
	}
}
