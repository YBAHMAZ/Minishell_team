/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_extract_key_value.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 10:02:24 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/07 10:08:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_extract_key_value(char *env, char **key, char **value)
{
	int		i;
	int		j;

	i = 0;
	while (env[i] && env[i] != '=')
		i++;
	*key = malloc(i + 1);
	*value = malloc(ft_strlen(env + i + 1) + 1);
	if (!*key || !*value)
		return (0);
	i = 0;
	while (env[i] && env[i] != '=')
	{
		(*key)[i] = env[i];
		i++;
	}
	(*key)[i] = '\0';
	j = 0;
	i++;
	while (env[i])
	{
		(*value)[j] = env[i];
		i++;
		j++;
	}
	return ((*value)[j] = '\0', 1);
}
