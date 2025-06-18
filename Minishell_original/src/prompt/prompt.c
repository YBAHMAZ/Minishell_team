/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 12:15:45 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/02 13:58:11 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*build_prompt(char *env_cwd)
{
	char	*prompt;
	char	*prefix;
	char	*suffix;
	char	*tmp;

	prefix = "\001\x1b[32;1m\002 ➜ \001\x1b[0m\002\001\x1b[36;1m\002[";
	suffix = "] $ \001\x1b[0m\002";
	if (!env_cwd)
		return (ft_strdup("minishell $ "));
	tmp = ft_strjoin(prefix, env_cwd);
	if (!tmp)
		return (ft_strdup("minishell $ "));
	prompt = ft_strjoin(tmp, suffix);
	free(tmp);
	if (!prompt)
		return (ft_strdup("minishell $ "));
	return (prompt);
}
