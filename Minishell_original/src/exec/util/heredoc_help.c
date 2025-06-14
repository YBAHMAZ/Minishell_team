/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_help.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 21:54:01 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/13 14:52:17 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	ft_putchar_fd(char c, int fd)
{
	if (fd != -1)
		write(fd, &c, 1);
}

void	ft_putendl_fd(char *s, int fd)
{
	int	i;

	if (!s || fd == -1)
		return ;
	i = 0;
	while (s[i])
	{
		ft_putchar_fd(s[i], fd);
		i++;
	}
	ft_putchar_fd('\n', fd);
}

int	handel_ctl(int status, int flag)
{
	static int	i = 0;

	if (flag == 0)
		i = status;
	if (flag == 1)
		return (i);
	return (status);
}

void	sigint_heredoc(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	handel_ctl(130, 0);
	close(0);
}
