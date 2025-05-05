/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handel.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 12:52:42 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/02 13:41:30 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"



int ft_handel(char **args, t_shell *shell)
{
    int  i = 0;

    if (strcmp(args[0], "$?") == 0 && args[1] == NULL)
    {
        printf("bash: %d: command not found\n", shell->exit_status);
        return 0;
    }
    else
        return 1;
    return 0;
}
