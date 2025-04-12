/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:10:17 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/10 16:56:06 by ybahmaz          ###   ########.fr       */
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
			global->path = ft_strdup(envp[i] + 5);
			if (!global->path)
				(ft_lstclear(&global->cmd), exit(1));
			return ;
		}
		i++;
	}
}

void	join_path_cmd(t_global *global, t_command *cmd)
{
	int		i;
	char	*tmp;

	i = 0;
	while (global->arr[i])
	{
		tmp = ft_strjoin(global->arr[i], cmd->content);
		free(global->arr[i]);
		global->arr[i] = tmp;
		if (global->arr[i] == NULL)
		{
			ft_free(global->arr, count_w(global->path, ':'));
			ft_lstclear(&cmd);
			free(global->path);
			exit(1);
		}
		i++;
	}
}

int	main_parsing(char *inp, char **envp)
{
	t_command	*command;
	t_global	global;
	int			i;

	command = NULL;
	global.path = NULL;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '"')
		{
			if (!check_args_err(inp))
				return (ft_print_error(inp, 'c'), free(inp), 1);
		}
		split_inp(inp);
		//ft_lstadd_back(&command, ft_lstnew(inp[i]));
		i++;
	}
	extract_path(envp, &global);
	global.arr = ft_split(global.path, ':');
	if (!global.arr)
		return (ft_lstclear(&command), free(global.path), 1);
	join_path_cmd(&global, command);
	i = 0;
	while (i < count_w(global.path, ':'))
	{
		printf("[%d]: %s\n", i+1, global.arr[i]);
		i++;
	}
	ft_lstclear(&command);
	ft_free(global.arr, count_w(global.path, ':'));
	free(global.path);
	return (0);
}
