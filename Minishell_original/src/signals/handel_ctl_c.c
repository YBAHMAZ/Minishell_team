/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handel_ctl_c.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 12:15:00 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/14 12:15:01 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	g_signal;

int	exit__status(int status, int flag)
{
	static int	var = 0;

	if (flag == 0)
		var = status;
	if (flag == 1)
		return (var);
	return (status);
}

void	handle_signal(int sig)
{
	(void)sig;
	if (g_signal == -1)
	{
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
		exit__status(130, 0);
	}
}

int	setup_signals(void)
{
	struct sigaction	sa;

	sa.sa_handler = handle_signal;
	sa.sa_flags = SA_RESTART;
	if (sigemptyset(&sa.sa_mask) == -1)
	{
		perror("sigemptyset failed");
		return (1);
	}
	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction failed for SIGINT");
		return (1);
	}
	if (signal(SIGQUIT, SIG_IGN) == SIG_ERR)
	{
		perror("signal failed for SIGQUIT");
		return (1);
	}
	return (0);
}
