/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:02:15 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/20 17:03:58 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int builtin_env(char **args, t_shell *shell , t_expand *exp, t_command *cmds)
{
    (void)args;
    (void)shell;
    (void)cmds;

    if (!exp->env)
        return (127);
    t_env *tmp = exp->env;
    while (tmp)
    {
        if (!ft_strrchr(tmp->value, '.') && !ft_strcmp(tmp->key, "PATH"))
        {
            if (tmp->value)
                printf("%s=%s\n", tmp->key, tmp->value);
        }
        tmp = tmp->next;
    }
    return 0;
}

