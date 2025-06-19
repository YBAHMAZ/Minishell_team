/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_envp.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/15 20:25:09 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/19 10:59:06 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	free_str_array(char **arr, int count)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (i < count)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static int	count_env(t_env *env)
{
	int	count;

	count = 0;
	while (env)
	{
		count++;
		env = env->next;
	}
	return (count);
}

static char	*join_env_var(t_env *env)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin(env->key, "=");
	if (!tmp)
		return (NULL);
	res = ft_strjoin(tmp, env->value);
	if (!res)
		return (free(tmp), NULL);
	free(tmp);
	return (res);
}

char	**str_envp(t_env *env)
{
	char	**str;
	int		i;
	int		size;

	size = count_env(env);
	str = (char **)malloc(sizeof(char *) * (size + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (env)
	{
		str[i] = join_env_var(env);
		if (!str[i])
		{
			free_str_array(str, i);
			return (NULL);
		}
		env = env->next;
		i++;
	}
	str[i] = NULL;
	return (str);
}
