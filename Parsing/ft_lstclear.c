/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 16:25:01 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/03 12:04:13 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_lstclear(t_command **lst)
{
	t_command	*tmp;

	tmp = *lst;
	while (tmp)
	{
		ft_free_array(tmp->content);
		tmp = (*lst)->next;
		free(*lst);
		*lst = tmp;
	}
}
