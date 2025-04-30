/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 12:15:45 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/14 12:16:39 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*build_prompt(void)
{
	char cwd[1024];
	char *prompt;
	char *prefix = "\001\033[0;32m\002┌─[FREE@PALESTINE] - [";
	char *suffix = "]\n└─[$] \001\033[0m\002";
	if (!getcwd(cwd, sizeof(cwd)))
		return (strdup("minishell $ "));
	size_t size = strlen(prefix) + strlen(cwd) + strlen(suffix) + 1;
	prompt = malloc(size);
	if (!prompt)
		return (strdup("minishell $ "));

	strcpy(prompt, prefix);
	strcat(prompt, cwd);
	strcat(prompt, suffix);

	return (prompt);
}




