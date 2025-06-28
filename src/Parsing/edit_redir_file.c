/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edit_redir_file.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 19:30:23 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/28 19:32:40 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_after_dollar(char *delimiter)
{
	int	i;

	i = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '$' && delimiter[i + 1] == '$')
			i += 2;
		else if (delimiter[i] == '$' && (delimiter[i + 1] == '\''
				|| delimiter[i + 1] == '\"'))
			return (1);
		else
			i++;
	}
	return (0);
}

static int	count_inside_quote(char *delimiter, int *i)
{
	int		len;
	char	q;

	q = delimiter[(*i)++];
	len = 1;
	while (delimiter[*i] && delimiter[*i] != q)
	{
		len++;
		(*i)++;
	}
	if (delimiter[*i] == q)
	{
		(*i)++;
		len++;
	}
	return (len);
}

static int	redir_file_len(char *delimiter)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '$' && delimiter[i + 1] == '$')
		{
			i += 2;
			len += 2;
		}
		if (delimiter[i] == '$' && (delimiter[i + 1] == '\''
				|| delimiter[i + 1] == '\"'))
		{
			i++;
			len += count_inside_quote(delimiter, &i);
		}
		else
		{
			i++;
			len++;
		}
	}
	return (len);
}

char	*edit_redir_file(char *delimiter)
{
	int		tab[2];
	char	*new;

	new = malloc(redir_file_len(delimiter) + 1);
	if (!new)
		return (NULL);
	tab[0] = 0;
	tab[1] = 0;
	while (delimiter[tab[0]])
	{
		if (delimiter[tab[0]] == '$' && delimiter[tab[0] + 1] == '$')
		{
			new[tab[1]++] = delimiter[tab[0]++];
			new[tab[1]++] = delimiter[tab[0]++];
		}
		else if (delimiter[tab[0]] == '$' && (delimiter[tab[0] + 1] == '\''
				|| delimiter[tab[0] + 1] == '\"'))
		{
			tab[0]++;
			filling_inside_quote(delimiter, new, &tab[0], &tab[1]);
		}
		else
			new[tab[1]++] = delimiter[tab[0]++];
	}
	return (free(delimiter), new[tab[1]] = '\0', new);
}
