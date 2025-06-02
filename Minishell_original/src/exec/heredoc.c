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


int handel_ctl(int status, int flag)
{
	static int i = 0;
	if (flag == 0)
		i = status;
	if (flag == 1)
		return i;
	return status;
}

void sigint_heredoc(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	handel_ctl(130, 0);
	close(0);
}
void	set_sigint_heredoc(void)
{
	struct sigaction	sa;

	sa.sa_handler = sigint_heredoc;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	signal(SIGQUIT, SIG_IGN);
}

void	reset_sigint_handler(void (*handler)(int))
{
	struct sigaction sa;

	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
}

int	handle_heredoc(char *delimiter, char *name_file, t_command *cmd, t_expand *exp, int fd)
{

	char	*line = NULL;
	char	*tmp = NULL;
	char	*joined = NULL;

	handel_ctl(0, 0);

	set_sigint_heredoc();

	while (1)
	{
		if (handel_ctl(0, 1) == 130)
			break;

		line = readline("> ");
		if (!line)
		{
			if (handel_ctl(0, 1) != 130)
				ft_putendl_fd("minishell: warning: heredoc delimited by end-of-file", 2);
			break;
		}

		if (ft_strcmp(line, delimiter))
		{
			free(line);
			break;
		}

		if (!is_contain_quote(exp->delimiter))
		{
			if (!ft_expanding(cmd, exp, 1, &line))
			{
				free(line);
				break;
			}
		}


		ft_putendl_fd(line, fd);

		free(line);
	}

	reset_sigint_handler(SIG_DFL);

	free(tmp);

	if (handel_ctl(0, 1) == 130)
		return (130);
	return (0);
}







	// fd = open(name_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	// if (fd < 0)
	// {
	// 	perror("minishell: heredoc");
	// 	return (1);
	// }

		// }

		// // if (access(name_file, F_OK) == 0)
	// close(fd);
		// // {
		// 	printf("---\n");








// // int heredoc_interrupted(int value, int set)
// // {
// // 	static int interrupted = 0;
// // 	if (set)
// // 		interrupted = value;
// // 	return interrupted;
// // }

// // void sigint_heredoc(int sig)
// // {
// // 	(void)sig;
// // 	write(1, "\n", 1);
// // 	heredoc_interrupted(1, 1);
// // }

// // void	handle_heredoc(char *delimiter, char *name_file, t_command *cmd,
// // 			t_expand *exp)
// // {
// // 	int		fd;
// // 	char	*line;
// // 	void	(*original_sigint)(int);

// // 	heredoc_interrupted(0, 1);

// // 	fd = open(name_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
// // 	if (fd < 0)
// // 	{
// // 		perror("minishell: heredoc");
// // 		exp->shell->exit_status = 1;
// // 		exit__status(exp->shell->exit_status, 0);
// // 		return ;
// // 	}

// // 	original_sigint = signal(SIGINT, sigint_heredoc);

// // 	while (1)
// // 	{
// // 		line = readline("> ");
// // 		if (!line)
// // 		{
// // 			printf("minishell: warning: heredoc delimited by end-of-file\n");
// // 			break ;
// // 		}

// // 		// if (heredoc_interrupted(0, 0))
// // 		// {
// // 		// 	free(line);
// // 		// 	break ;
// // 		// }

// // 		if (ft_strcmp(line, delimiter) == 0) 
// // 		{
// // 			free(line);
// // 			break ;
// // 		}

// // 		if (!is_contain_quote(delimiter))
// // 		{
// // 			if (!ft_expanding(cmd, exp, 1, &line))
// // 			{
// // 				free(line);
// // 				break ;
// // 			}
// // 		}

// // 		write(fd, line, ft_strlen(line));
// // 		write(fd, "\n", 1);
// // 		free(line);
// // 	}

// // 	close(fd);

// // 	signal(SIGINT, original_sigint);

// // }













// int handel_ctl(int status, int flag)
// {
// 	static int i = 0;
// 	if (flag == 0)
// 		i = status;
// 	if (flag == 1)
// 		return i;
// 	return status;
// }

// void sigint_heredoc(int sig)
// {
// 	(void)sig;
// 	write(1, "\n", 1);
// 	rl_replace_line("", 0);
// 	rl_on_new_line();
// 	rl_redisplay();
// 	handel_ctl(130, 0);
// 	rl_done = 1;
// }

// void	handle_heredoc(char *delimiter, char *name_file, t_command *cmd,
// 			t_expand *exp)
// {
// 	int		fd;
// 	char	*line;
// 	void	(*original_sigint)(int);

// 	fd = open(name_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
// 	if (fd < 0)
// 	{
// 		perror("minishell: heredoc");
// 		exp->shell->exit_status = 1;
// 		exit__status(exp->shell->exit_status, 0);
// 		return ;
// 	}
// 	struct sigaction	sa;

// 	sa.sa_handler = sigint_heredoc;
// 	sa.sa_flags = 0;
// 	sigemptyset(&sa.sa_mask);
// 	sigaction(SIGINT, &sa, NULL);

// 	while (1)
// 	{
// 		if (handel_ctl(0, 1))
// 		{
// 			exp->shell->exit_status = handel_ctl(0, 1);
// 			handel_ctl(0, 0);
// 			break;
// 		}
// 		else
// 		{
// 			int saved_stdin = dup(STDIN_FILENO);
// 			dup2(g_pipe[0], STDIN_FILENO);
// 			line = readline("> ");
// 			dup2(saved_stdin, STDIN_FILENO);
// 			close(saved_stdin);
// 			if (!line)
// 			{
// 				printf("minishell: warning: heredoc delimited by end-of-file\n");
// 				break ;
// 			}
			
// 			if (ft_strcmp(line, delimiter))
// 			{
// 				free(line);
// 				break ;
// 			}
// 			if (!is_contain_quote(exp->delimiter))
// 			{
// 				if (!ft_expanding(cmd, exp, 1, &line))
// 				{
// 					free(line);
// 					break ;
// 				}
// 			}
// 			write(fd, line, ft_strlen(line));
// 			write(fd, "\n", 1);
// 			free(line);
// 		}
// 	}
// 	close(fd);
// }

