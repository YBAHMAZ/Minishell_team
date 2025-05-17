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

//------------------------------------- init shell ------------------
// char *get_key(char *str)
// {
// 	int i = 0;
// 	while (str[i] && str[i] != '=')
// 		i++;
// 	char *new_str = (char *)malloc(sizeof(char) * (i + 1));
// 	i = 0;
// 	while (str[i] && str[i] != '=')
// 	{
// 		new_str[i] = str[i];
// 		i++;
// 	}
// 	new_str[i] = '\0';
// 	return (new_str);
// }

// char *get_value(char *str)
// {
// 	int i = 0;
// 	while (str[i] && str[i] != '=')
// 		i++;
// 	if (!str[i])
// 		return strdup("");
// 	i++;
// 	int len = ft_strlen(str + i);
// 	char *new_str = malloc(len + 1);
// 	if (!new_str)
// 		return NULL;
// 	strcpy(new_str, str + i);
// 	return new_str;
// }

// t_env *creat_node(char *key, char *value)
// {
// 	t_env *node = malloc(sizeof(t_env));
// 	if (!node)
// 		return NULL;
// 	node->key = key;
// 	node->value = value;
// 	node->next = NULL;
// 	node->prev = NULL;
// 	return node;
// }

// void append_node(t_env **head, char *key, char *value)
// {
// 	t_env *new = creat_node(key, value);
// 	if (!*head)
// 	{
// 		*head = new;
// 		return;
// 	}
// 	t_env *tmp = *head;
// 	while (tmp->next)
// 		tmp = tmp->next;
// 	tmp->next = new;
// 	new->prev = tmp;
// }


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
    shell->heredoc_fd = -1;
    shell->pid = -1;
    char *path_value = ft_getenv(env, "PATH");
    if (path_value)
    {
        shell->path = ft_split(path_value, ":");
    }
    else
    {
        shell->path = ft_split("/usr/local/bin:/usr/local/sbin:/usr/bin:/usr/sbin:/bin:/sbin:.", ":");
    }
}

void free_old_shell(t_shell *shell)
{
    int i = 0;
    while (shell->env[i])
    {
        free(shell->env[i]);
        i++;
    }
    free(shell->env);
    i = 0;
    while (shell->path[i])
    {
        free(shell->path[i]);
        i++;
    }
    free(shell->path);
    // if (!shell->cwd)
    //     free(shell->cwd);
}

void update_shell(t_shell *shell, t_env *env)
{
    // shell->cwd = ft_getenv(env, "PWD");
    shell->env = str_envp(env);
    char *path_value = ft_getenv(env, "PATH");
    if (path_value)
    {
        shell->path = ft_split(path_value, ":");
    }
    else
    {
        shell->path = ft_split("/usr/local/bin:/usr/local/sbin:/usr/bin:/usr/sbin:/bin:/sbin:.", ":");
    }
}
