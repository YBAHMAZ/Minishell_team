/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_cwd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 11:29:50 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/15 16:14:46 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	update_cwd(t_shell *shell)
{
	char	*cwd;
	char	*old;

	cwd = getcwd(NULL, 0);
	old = shell->cwd;
	if (cwd)
		shell->cwd = cwd;
	else if (old)
	{
		perror("cd: error retrieving current directory\
: getcwd: cannot access parent directories");
		shell->cwd = ft_strjoin(old, "/..");
	}
	else
	{
		printf("getcwd: cannot access parent directories: No such file or directory\n");
		shell->cwd = NULL;
		// shell->cwd = ft_strdup("pwd: error retrieving current directory");
	}
	if (old)
		free(old);
}
