/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:25:01 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/07 10:08:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	ft_lstclear_redirs(t_redir **lst)
{
	t_redir		*tmp;
	
	tmp = *lst;
	while (tmp)
	{
		free(tmp->file);
		tmp = (*lst)->next;
		free(*lst);
		*lst = tmp;
	}
}

void	ft_lstclear_cmd(t_command **lst)
{
	t_command	*tmp;

	tmp = *lst;
	while (tmp)
	{
		ft_free_array(tmp->args);
		ft_lstclear_redirs(&tmp->redirs);
		tmp = (*lst)->next;
		free(*lst);
		*lst = tmp;
	}
}

void	ft_lstclear_env(t_env **lst)
{
	t_env	*tmp;

	tmp = *lst;
	while (tmp)
	{
		free(tmp->key);
		free(tmp->value);
		tmp = (*lst)->next;
		free(*lst);
		*lst = tmp;
	}
}
