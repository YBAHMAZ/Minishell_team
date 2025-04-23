/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 15:41:29 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/09 16:08:33 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_lstadd_back_command(t_command **lst, t_command *new)
{
	t_command	*temp;

	
	if (!lst || !new)
		return (0);
	if (*lst == NULL)
	{
		*lst = new;
		return (1);
	}
	temp = *lst;
	while (temp->next)
		temp = temp->next;
	temp->next = new;
	return (1);
}

int	ft_lstadd_back_redir(t_redir **lst, t_redir *new)
{
	t_redir	*temp;

	
	if (!lst || !new)
		return (0);
	if (*lst == NULL)
	{
		*lst = new;
		return (1);
	}
	temp = *lst;
	while (temp->next)
		temp = temp->next;
	temp->next = new;
	return (1);
}

int	ft_lstadd_back_expand(t_expand **lst, t_expand *new)
{
	t_expand	*tmp;

	if (!lst || !new)
		return (0);
	if (*lst == NULL)
	{
		*lst = new;
		return (1);
	}
	tmp = *lst;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	return (1);
}