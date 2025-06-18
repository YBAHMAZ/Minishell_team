/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_extract_key_value.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:02:24 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/18 15:13:38 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	filling_key_value(char *env, char **key, char **value)
{
	int	i;
	int	j;

	i = 0;
	while (env[i] && env[i] != '=' && env[i] != '+')
	{
		(*key)[i] = env[i];
		i++;
	}
	(*key)[i] = '\0';
	if (!env[i])
	{
		free(*value);
		*value = NULL;
		return ;
	}
	j = 0;
	if (env[i] == '+')
		i++;
	if (env[i] == '=')
		i++;
	while (env[i])
		(*value)[j++] = env[i++];
	(*value)[j] = '\0';
}

int	ft_extract_key_value(char *env, char **key, char **value)
{
	int		i;

	i = 0;
	while (env[i] && env[i] != '=' && env[i] != '+')
		i++;
	*key = malloc(i + 1);
	if (!*key)
		return (0);
	if (env[i] == '+')
		i++;
	if (env[i] == '=')
		i++;
	*value = malloc(ft_strlen(env + i) + 1);
	if (!*value)
		return (free(*key), 0);
	return (filling_key_value(env, key, value), 1);
}
