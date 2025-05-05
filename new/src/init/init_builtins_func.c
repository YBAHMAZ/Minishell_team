/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_builtins_func.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/21 15:44:32 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/02 13:42:50 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_init_builtins *ft_lstnew(char *name, int (*func)(char **, t_shell *))
{
	t_init_builtins *node = malloc(sizeof(t_init_builtins));
	if (!node)
		return NULL;
	node->name = name;
	node->func = func;
	node->next = NULL;
	return node;
}

void ft_lstadd_back(t_init_builtins **lst, t_init_builtins *new)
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
	ft_lstadd_back(builtins, ft_lstnew("echo", &builtin_echo));
	ft_lstadd_back(builtins, ft_lstnew("cd", &builtin_cd));
	ft_lstadd_back(builtins, ft_lstnew("pwd", &builtin_pwd));
	ft_lstadd_back(builtins, ft_lstnew("exit", &builtin_exit));
	ft_lstadd_back(builtins, ft_lstnew("$?", &ft_handel));
}


