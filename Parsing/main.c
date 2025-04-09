/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:10:17 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/09 16:09:02 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_args_err(char *av)
{
	int	i;

	i = 0;
	while (av[i])
	{
		if (av[i] == ' ')
			return (0);
		i++;
	}
	return (1);
}

void 	extract_path(char **envp, t_global *global)
{
	int			i;
	;

	i = 0;
	while (envp[i])
	{
		if (ft_strstr(envp[i], "PATH=/"))
		{
			global->path = ft_strdup(envp[i]);
			return ;
		}
		i++;
	}
}

void	join_path_cmd(t_global *global, t_command *cmd)
{
	int	i;

	i = 0;
	while (global->arr[i])
	{
		global->arr[i] = ft_strjoin(global->arr[i], cmd->content);
		if (global->arr[i] == NULL)
		{
			ft_free(global->arr, count_w(global->path, ':'));
			exit(1);
		}
		i++;
	}
}

int main(int ac, char **av, char **envp)
{
	t_command	*command;
	t_global	global;
	int			i;

	command = NULL;
	global.path = NULL;
	i = 1;
	while (i < ac)
	{
		if (!check_args_err(av[i]))
			return (write(2, "Command '%s' not Found\n", 23), 1);
		ft_lstadd_back(&command, ft_lstnew(av[i]));
		i++;
	}	
	extract_path(envp, &global);
	global.arr = ft_split(global.path, ':');
	join_path_cmd(&global, command);
	i = 0;
	while (i < count_w(global.path, ':'))
	{
		printf("[%d]: %s\n", i+1, global.arr[i]);
		i++;
	}	
	return (0);
}
