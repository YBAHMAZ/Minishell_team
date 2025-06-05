/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_cwd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 11:29:50 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/05 15:33:16 by ybahmaz          ###   ########.fr       */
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
		shell->cwd = ft_strdup(".");
	free(old);
}
