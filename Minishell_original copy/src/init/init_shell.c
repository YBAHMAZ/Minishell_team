/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 16:22:17 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 11:41:49 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


char **str_envp(t_env *env)
{
    t_env *tmp = env;
    t_env *head = env;
    char *str_tmp;
    int i = 0;
    while (tmp)
    {
        i++;
        tmp = tmp->next;
    }
    char **str = (char **)malloc((i + 1) * sizeof(char *));    
    if (!str)
        NULL;
    i = 0;
    while (head)
    {
        str_tmp = ft_strjoin(head->key, "=");
        str[i] = ft_strjoin(str_tmp ,head->value);
        free(str_tmp);
        i++;
        head = head->next;
    }
    str[i] = NULL;
    return str;
}

char *ft_getenv(t_env *env, char *str)
{
    t_env *tmp = env;

    while (tmp)
    {
        if(ft_strcmp(tmp->key, str))
            return tmp->value;
        tmp = tmp->next;
    }
    return NULL;
}


void init_shell(t_shell *shell, t_env *env)
{
	shell->cwd = NULL;
    update_cwd(shell);
    shell->env = str_envp(env);
    shell->exit_status = 0;
    exit__status(shell->exit_status, 0);
    shell->heredoc_count = 0;
    shell->pid = NULL;
    shell->heredoc_files = NULL;
    shell->prev_pipe_read = -1;
    char *path_value = ft_getenv(env, "PATH");
    if (path_value)
    {
        shell->path = ft_split(path_value, ":");
    }
}

void free_old_shell(t_shell *shell)
{
    ft_free_array(shell->env);
    shell->env = NULL;
    ft_free_array(shell->path);
    shell->path = NULL;
    free(shell->pid);
    shell->pid = NULL;
}

void update_shell(t_shell *shell, t_env *env)
{
    shell->pid = NULL;
    shell->prev_pipe_read = -1;
    shell->env = str_envp(env);
    char *path_value = ft_getenv(env, "PATH");
    if (path_value)
        shell->path = ft_split(path_value, ":");
    else
        shell->path = NULL;
}
