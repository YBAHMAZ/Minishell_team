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

t_init_builtins	*ft_lstnew_new(char *name,
	int (*func)(char **, t_shell *, t_expand *, t_command *))
{
	t_init_builtins	*node;

	node = malloc(sizeof(t_init_builtins));
	if (!node)
		return (NULL);
	node->name = name;
	node->func = func;
	node->next = NULL;
	return (node);
}

int	ft_lstadd_back_new(t_init_builtins **lst, t_init_builtins *new)
{
	t_init_builtins	*cur;

	if (!lst || !new)
		return (0);
	if (*lst == NULL)
		*lst = new;
	else
	{
		cur = *lst;
		while (cur->next)
			cur = cur->next;
		cur->next = new;
	}
	return (1);
}

int	ft_init_builtins(t_init_builtins **builtins)
{
	if (!ft_lstadd_back_new(builtins, ft_lstnew_new("echo", &builtin_echo)))
		return (0);
	if (!ft_lstadd_back_new(builtins, ft_lstnew_new("cd", &builtin_cd)))
		return (0);
	if (!ft_lstadd_back_new(builtins, ft_lstnew_new("pwd", &builtin_pwd)))
		return (0);
	if (!ft_lstadd_back_new(builtins, ft_lstnew_new("exit", &builtin_exit)))
		return (0);
	if (!ft_lstadd_back_new(builtins,
			ft_lstnew_new("export", &ft_built_export)))
		return (0);
	if (!ft_lstadd_back_new(builtins, ft_lstnew_new("unset", &ft_built_unset)))
		return (0);
	if (!ft_lstadd_back_new(builtins, ft_lstnew_new("env", &builtin_env)))
		return (0);
	return (1);
}
