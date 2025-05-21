/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_cwd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 11:29:50 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/20 20:47:55 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void update_cwd(t_shell *shell)
{
    char *cwd = getcwd(NULL, 0);
    char *old = shell->cwd;

    if (cwd)
    {
        shell->cwd = cwd;
    }
    else if (old)
    {
        perror("cd: error retrieving current directory: getcwd: cannot access parent directories");
        shell->cwd = ft_strjoin(old, "/..");
    }
    else
    {
        shell->cwd = ft_strdup(".");
    }
    free(old);
}