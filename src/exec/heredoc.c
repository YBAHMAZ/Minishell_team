/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:14:54 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/12 23:36:37 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	set_sigint_heredoc(void)
{
	struct sigaction	sa;

	sa.sa_handler = sigint_heredoc;
	if (-1 == sigemptyset(&sa.sa_mask))
		return (0);
	sa.sa_flags = 0;
	if (-1 == sigaction(SIGINT, &sa, NULL))
		return (0);
	signal(SIGQUIT, SIG_IGN);
	return (1);
}

int	reset_sigint_handler(void (*handler)(int))
{
	struct sigaction	sa;

	sa.sa_handler = handler;
	if (-1 == sigemptyset(&sa.sa_mask))
		return (0);
	sa.sa_flags = 0;
	if (-1 == sigaction(SIGINT, &sa, NULL))
		return (0);
	return (1);
}

int	is_end_of_heredoc(char *line, char *delimiter,
		int *fd, int ctrl_status)
{
	(void)fd;
	if (!line)
	{
		if (ctrl_status != 130)
			ft_putendl_fd("minishell: warning: heredoc "
				"delimited by end-of-file", 2);
		return (1);
	}
	if (ft_strcmp(line, delimiter))
	{
		free(line);
		return (1);
	}
	return (0);
}

int	process_heredoc_line(char **line, t_command *cmd, t_expand *exp, int fd)
{
	if (!is_contain_quote(exp->delimiter))
	{
		if (!ft_expanding(cmd, exp, 1, line))
			return (0);
	}
	ft_putendl_fd(*line, fd);
	return (1);
}

int	handle_heredoc(
		t_command *cmd, t_expand *exp, int fd)
{
	char	*line;

	handel_ctl(0, 0);
	if (!set_sigint_heredoc())
		return (-1);
	while (1)
	{
		if (handel_ctl(0, 1) == 130)
			break ;
		line = readline("> ");
		if (is_end_of_heredoc(line, exp->filename, &fd, handel_ctl(0, 1)))
			break ;
		if (!process_heredoc_line(&line, cmd, exp, fd))
		{
			free(line);
			break ;
		}
		free(line);
	}
	rl_clear_history();
	if (!reset_sigint_handler(SIG_DFL))
		return (-1);
	if (handel_ctl(0, 1) == 130)
		return (130);
	return (0);
}
