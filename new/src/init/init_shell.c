/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 16:22:17 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 11:09:32 by hkhairi          ###   ########.fr       */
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


// char **str_envp(t_env *env)
// {
//     t_env *tmp = env;
//     t_env *head = env;
//     int i = 0;
//     while (tmp)
//     {
//         i++;
//         tmp = tmp->next;
//     }
//     char **str = malloc();    

    
// }


void init_shell(t_shell *shell, t_env *env)
{
    // shell->env = env;
    shell->exit_status = 0;
    shell->heredoc_fd = -1;
    shell->pid = -1;
    shell->path = ft_split(getenv("PATH"), ':');
}
