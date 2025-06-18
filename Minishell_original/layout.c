/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:16:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 11:45:34 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

extern int	g_signal;

int	main(int argc, char **argv, char **envp)
{
	t_expand		*exp;
	int				state;

	// if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO))
	// 	return (1);
	(void)argc;
	(void)argv;
	state = 0;
	g_signal = 1;
	if (setup_signals())
		return (1);
	if (!init_all(&exp, envp))
		return (1);
	handle_input_loop(exp);
	state = exp->shell->exit_status;
	clean_exit(exp);
	return (state);
}
