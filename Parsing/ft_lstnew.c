/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 15:42:42 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/09 16:08:36 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_command	*ft_lstnew(char **content, int type)
{
	t_command	*new;

	//* check if content is NULL
	if (!content || *content == NULL)
		return (NULL);
	new = malloc(sizeof(t_command));
	if (!new)
		return (NULL);
	new->content = content;
	new->type = type;
	new->next = NULL;

	return (new);
}
