#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
/*
int	handle_heredoc_fork(
	t_command *cmds, t_command *cmd, t_expand *exp, char *filename,
	char *heredoc_path, t_redir *redir)
{
	pid_t	pid;
	int		status;
	int		code;
	t_command *tmp;

	pid = fork();
	if (pid == 0)
	{
		close(redir->fd_read);
		(signal(SIGINT, SIG_DFL), signal(SIGQUIT, SIG_DFL));
		code = handle_heredoc(filename,
				cmd, exp, redir->fd_write);
		printf("code is %d\n", code);
		close(redir->fd_write);
		redir->fd_write = -1;
		tmp = cmds;
		while (tmp)
		{
			while (tmp->redirs)
			{
				if (tmp->redirs->type == REDIR_HEREDOC)
				{
					if (tmp->redirs->fd_read != -1)
					{
						close(tmp->redirs->fd_read);
						tmp->redirs->fd_read = -1;
					}
				}
				free(redir->file);
				tmp->redirs = tmp->redirs->next;
				free(redir);
			}
			tmp = tmp->next;
		}
		cleanup_heredocs(exp->shell);

		free_command_list(&cmds, exp);
		ft_free_expand(exp);
		rl_clear_history();
		(free(heredoc_path),
			free(filename), exit(code));
	}
	if (pid < 0)
		return (perror("fork"), free(heredoc_path), free(filename), -1);
	close(redir->fd_write);
	redir->fd_write = -1;


	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
	{	
		return (exp->shell->exit_status = 128 + WTERMSIG(status), -1);
	}
	if (WIFEXITED(status))
	{
		code = WEXITSTATUS(status);
		if (code != 0)
			return (exp->shell->exit_status = code, exp->shell->exit_status);
	}
	return (0);
}
	*/

int	main(void)
{
	int		pipefd[2];
	pid_t	pid;
	char	c;
	int		fd;

	if (pipe(pipefd) == -1)
		return (perror("pipe"), 1);
	pid = fork();
	if (pid < 0)
		return (perror("fork"), 1);
	if (pid == 0)
	{
		close(pipefd[0]);
		write(pipefd[1], "hello from heredoc\n", 19);
		close(pipefd[1]);
		exit(0);
	}
	close(pipefd[1]);
	fd = open("/tmp/heredoc_test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (perror("open"), 1);

	while (read(pipefd[0], &c, 1) > 0)
		write(fd, &c, 1);

	close(pipefd[0]);
	close(fd);
	return (0);
}
