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

t_command	*ft_lstnew_command(char **content)
{
	t_command	*new;

	//* check if content is NULL
	if (!content || *content == NULL)
		return (NULL);
	new = malloc(sizeof(t_command));
	if (!new)
		return (NULL);
	new->content = content;
	new->redirs = NULL;
	new->next = NULL;
	return (new);
}
t_env	*ft_lstnew_env(char *env)
{
	t_env	*new;

	new = malloc(sizeof(t_env));
	if (!new)
		return (NULL);
	if (!ft_extract_key_value(env, &new->key, &new->value))
		return (NULL);
	new->back = new;
	new->next = NULL;
	return (new);
}

t_redir	*ft_lstnew_redir(char *file, t_redir_type type)
{
	t_redir	*new;

	//* check if content is NULL
	new = malloc(sizeof(t_redir));
	if (!new)
		return (NULL);
	new->file = ft_strdup(file);
	if (!new->file)
		return (free(new), NULL);
	new->type = type;
	new->next = NULL;
	return (new);
}
