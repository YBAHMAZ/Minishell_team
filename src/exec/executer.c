/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 18:13:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/14 10:14:10 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void handle_redirections(t_command *cmd)
{
    t_redir *redir = cmd->redirs;
    while (redir)
    {
        int fd;
        if (redir->type == 0) // <
            fd = open(redir->file, O_RDONLY);
        else if (redir->type == 1) // << heredoc (not implemented here)
            fd = open(".heredoc_tmp", O_RDONLY);
        else if (redir->type == 2) // >
            fd = open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        else if (redir->type == 3) // >>
            fd = open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        else
            fd = -1;

        if (fd < 0)
        {
            perror("open");
            exit(EXIT_FAILURE);
        }

        if (redir->type == 0 || redir->type == 1)
        {
            dup2(fd, STDIN_FILENO);
            cmd->fd_in = fd;
        }
        else
        
        {
            dup2(fd, STDOUT_FILENO);
            cmd->fd_out = fd;
        }
        close(fd);
        redir = redir->next;
    }
}

void	update_commands(t_command *cmds, t_shell *glob)
{
	t_command *tmp = cmds;
	char *full_path = NULL;
	int i = 0;

	while (tmp)
	{
		if (tmp->args && tmp->args[0])
		{
			i = 0;
			while (glob->path[i])
			{
				size_t len = strlen(glob->path[i]) + strlen(tmp->args[0]) + 2;
                full_path = ft_strjoin(glob->path[i], tmp->args[0]);

				if (access(full_path, X_OK) == 0)
				{
					// free(tmp->content[0]);
					tmp->args[0] = full_path;
					// printf("%s\n", full_path);
					break ;
				}
				free(full_path);
				full_path = NULL;
				i++;
			}
		}
		tmp = tmp->next;
	}
}

void execute(t_shell *shell, t_command *cmds)
{
    t_command *cmd = cmds;
    int prev_pipe_read = -1;
    int status;

    while (cmd)
    {
        if (cmd->next && pipe(cmd->pipe) < 0)
        {
            perror("pipe");
            return;
        }

        pid_t pid = fork();
        if (pid == 0)
        {
            if (prev_pipe_read != -1)
            {
                dup2(prev_pipe_read, STDIN_FILENO);
                close(prev_pipe_read);
            }

            if (cmd->next)
            {
                close(cmd->pipe[0]);
                dup2(cmd->pipe[1], STDOUT_FILENO);
                close(cmd->pipe[1]);
            }

            handle_redirections(cmd);

            execvp(cmd->args[0], cmd->args);
            perror("execvp");
            exit(EXIT_FAILURE);
        }
        else if (pid > 0)
        {
            shell->pid = pid;
            if (prev_pipe_read != -1)
                close(prev_pipe_read);

            if (cmd->next)
            {
                close(cmd->pipe[1]);
                prev_pipe_read = cmd->pipe[0];
            }
        }
        else
        {
            perror("fork");
            return;
        }

        cmd = cmd->next;
    }

    while (wait(&status) > 0);
    shell->exit_status = WEXITSTATUS(status);
}
