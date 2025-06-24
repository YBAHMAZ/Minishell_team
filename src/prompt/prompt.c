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

	prefix = " ➜ [";
	suffix = "] $ ";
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
