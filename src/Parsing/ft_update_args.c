/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_update_args.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 11:44:14 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/28 16:56:09 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_cmd_len(char *str)
{
	int		i;
	char	quote;
	int		n;

	i = 0;
	n = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
		{
			quote = str[i];
			i++;
			while (str[i] && str[i] != quote)
			{
				n++;
				i++;
			}
		}
		else
			n++;
		i++;
	}
	return (n);
}

int	is_contain_quote(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'' || str[i] == 14 || str[i] == 15)
			return (1);
		i++;
	}
	return (0);
}

static void	fill_inside_quote(char *str, char *new, int *i, int *j)
{
	char	quote;

	quote = str[*i];
	(*i)++;
	while (str[*i] && str[*i] != quote)
	{
		if (str[*i] == 14)
			new[*j] = '\"';
		else if (str[*i] == 15)
			new[*j] = '\'';
		else
			new[*j] = str[*i];
		(*j)++;
		(*i)++;
	}
}

char	*ft_update_args(char *str)
{
	char	*new;
	int		i;
	int		j;

	i = 0;
	j = 0;
	new = malloc(ft_cmd_len(str) + 1);
	if (!new)
		return (free(str), NULL);
	while (str[i])
	{
		if (str[i] == '\"' || str[i] == '\'')
			fill_inside_quote(str, new, &i, &j);
		else
		{
			if (str[i] == 14)
				new[j++] = '\"';
			else if (str[i] == 15)
				new[j++] = '\'';
			else
				new[j++] = str[i];
		}
		i++;
	}
	return (new[j] = '\0', free(str), new);
}
