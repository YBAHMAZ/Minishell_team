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
	static int var = 0;

	if (flag == 0)
		var = status;
	// printf("%d", status);
	if (flag == 1)
		return (var);

	return (status);
}

void	handle_signal(int sig)
{
	if (g_signal == -1)
	{
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
		exit__status(130, 0);
		// g_signal = 130;
	}

}

void	setup_signals()
{
	struct sigaction	sa;

	sa.sa_handler = handle_signal;
	sa.sa_flags = SA_RESTART;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
}



	