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

#include "../../minishell.h"

//*	Must remove it!
t_command	*ft_lstnew_command(char **args)
{
	t_command	*new;

	if (!args || *args == NULL)
		return (NULL);
	new = malloc(sizeof(t_command));
	if (!new)
		return (NULL);
	new->args = args;
	new->redirs = NULL;
	new->next = NULL;
	return (new);
}

t_new	*ft_lstnew_spec(char *str_spec, int index, int node)
{
	t_new	*new;

	if (!str_spec)
		return (NULL);
	new = malloc(sizeof(t_new));
	if (!new)
		return (NULL);
	new->str_spec = str_spec;
	if (!new->str_spec)
		return (free(new), NULL);
	new->next = NULL;
	new->index = index;
	new->node = node;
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
	new->back = NULL;
	new->next = NULL;
	return (new);
}

t_redir	*ft_lstnew_redir(char *file, t_redir_type type, int aimbeg)
{
	t_redir	*new;

	new = malloc(sizeof(t_redir));
	if (!new)
		return (NULL);
	new->file = ft_strdup(file);
	if (!new->file)
		return (free(new), NULL);
	new->type = type;
	new->is_aimbeg = aimbeg;
	new->fd_read = -1;
	new->fd_write = -1;
	new->next = NULL;
	return (new);
}

t_list	*ft_listnew_herdoc(char *content)
{
	t_list	*new;

	new = malloc(sizeof(t_list));
	if (!new)
		return (NULL);
	new->content = ft_strdup(content);
	if (!new->content)
		return (free(new), NULL);
	new->next = NULL;
	return (new);
}
