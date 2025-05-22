/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_builtins_func.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 15:44:32 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 16:52:06 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_init_builtins *ft_lstnew_new(char *name, int (*func)(char **, t_shell *, t_expand *, t_command *))
{
	t_init_builtins *node = malloc(sizeof(t_init_builtins));
	if (!node)
		return NULL;
	node->name = name;
	node->func = func;
	node->next = NULL;
	return node;
}

void ft_lstadd_back_new(t_init_builtins **lst, t_init_builtins *new)
{
	if (!lst || !new)
		return;
	if (*lst == NULL)
		*lst = new;
	else
	{
		t_init_builtins *cur = *lst;
		while (cur->next)
			cur = cur->next;
		cur->next = new;
	}
}

void ft_init_builtins(t_init_builtins **builtins)
{
	ft_lstadd_back_new(builtins, ft_lstnew_new("echo", &builtin_echo));
	ft_lstadd_back_new(builtins, ft_lstnew_new("cd", &builtin_cd));
	ft_lstadd_back_new(builtins, ft_lstnew_new("pwd", &builtin_pwd));
	ft_lstadd_back_new(builtins, ft_lstnew_new("exit", &builtin_exit));
	ft_lstadd_back_new(builtins, ft_lstnew_new("$?", &ft_handel));
	ft_lstadd_back_new(builtins, ft_lstnew_new("export", &ft_built_export));
	ft_lstadd_back_new(builtins, ft_lstnew_new("unset", &ft_built_unset));
	ft_lstadd_back_new(builtins, ft_lstnew_new("env", &builtin_env));
}


