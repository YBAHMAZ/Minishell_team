/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handel.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 12:52:42 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 16:42:33 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"



int ft_handel(char **args, t_shell *shell , t_expand *exp, t_command *cmds)
{
    int  i;
    
    i = 0;
    (void)exp;
    if (strcmp(args[0], "$?") == 0 && args[1] == NULL)
    {
        printf("bash: %d: command not found\n", shell->exit_status);
        return 0;
    }
    else
        return 1;
    return 0;
}
