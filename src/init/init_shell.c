/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 16:22:17 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/14 10:07:48 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void init_shell(t_shell *shell, char **env)
{
    shell->env = env;
    shell->exit_status = 0;
    shell->heredoc_fd = -1;
    shell->pid = -1;
    shell->path = ft_split(getenv("PATH"), ':');
    // setup_signals();
}
