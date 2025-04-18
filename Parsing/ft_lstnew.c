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

#include "parsing.h"

t_command	*ft_lstnew(char **content)
{
	t_command	*new;

	//* check if content is NULL
	if (!content || *content == NULL)
		return (NULL);
	new = malloc(sizeof(t_command));
	if (!new)
		return (NULL);
	new->content = content;
	new->redirs->file = NULL;
	new->redirs->type = -1;
	new->redirs->next = NULL;
	new->next = NULL;
	return (new);
}
