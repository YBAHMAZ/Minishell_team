/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 18:24:53 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/24 13:11:09 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


int	builtin_cd(char **args, t_shell *shell)
{
	const char *path;
	
	//! if i enter just cd 
	if (!args[1] || strcmp(args[1], "~") == 0)
		path = getenv("HOME");
	else
		path = args[1];

	if (!path)
	{
		write(2, "cd: HOME not set\n", 17);
		return (1);
	}

	if (chdir(path) != 0)
	{
		perror("cd");
		return (1);
	}
	return (0);
}



