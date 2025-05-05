/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 18:13:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/03 15:11:22 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"




char *remove_quotes(char *str)
{
    if (!str) return NULL;

    size_t len = strlen(str);
    if (len >= 2 && ((str[0] == '\'' && str[len-1] == '\'') || 
                     (str[0] == '"' && str[len-1] == '"')))
    {
        char *result = strndup(str + 1, len - 2);
        free(str);
        return result;
    }
    return str;
}


void handle_redirections(t_command *cmd)
{
    t_redir *redir = cmd->redirs;
    while (redir)
    {
        // Remove quotes but preserve spaces
        char *filename = remove_quotes(strdup(redir->file));
        
        int fd;
        if (redir->type == REDIR_IN) // <
            fd = open(filename, O_RDONLY);
        else if (redir->type == REDIR_HEREDOC) // <<
            fd = open(".heredoc_tmp", O_RDONLY);
        else if (redir->type == REDIR_OUT) // >
            fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        else if (redir->type == REDIR_APPEND) // >>
            fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
        else
            fd = -1;

        if (fd < 0)
        {
            perror("open");
            exit(EXIT_FAILURE);
        }

        if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
        {
            if (cmd->fd_in != STDIN_FILENO)
                close(cmd->fd_in);
            cmd->fd_in = fd;
            dup2(fd, STDIN_FILENO);
        }
        else
        {
            if (cmd->fd_out != STDOUT_FILENO)
                close(cmd->fd_out);
            cmd->fd_out = fd;
            dup2(fd, STDOUT_FILENO);
        }
        
        // Don't close fd here - we're using it in dup2
        free(filename);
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
					free(tmp->args[0]);
					tmp->args[0] = full_path;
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

char *basename(char *path)
{
    if (!path)
        return NULL;
    char *slash = strrchr(path, '/');
    if (slash)
        return slash + 1;
    return path;
}


// char *basename(char *str)
// {
//     int lent = ft_strlen(str);
//     while (str[lent - 1] != '/' && str[lent - 1])
//     {
//         lent--;           
//     }
//     return str + lent;
// }

int handle_builtins(t_command *cmd, t_shell *shell, t_init_builtins *builtins)
{
	t_init_builtins *cur = builtins;
    char *cmd_name = basename(cmd->args[0]);
	while (cur)
	{
		if (strcmp(cmd_name, cur->name) == 0)
		{
			int status = cur->func(cmd->args, shell);
			shell->exit_status = status;
			return 1; 
		}
		cur = cur->next;
	}
	return 0;
}

void execute(t_shell *shell, t_command *cmds, t_init_builtins *builtins)
{
	t_command *cmd = cmds;
	int prev_pipe_read = -1;
	int status;

	while (cmd)
	{
		if (!cmd->next && handle_builtins(cmd, shell, builtins))
		{
			cmd = cmd->next;
			continue;
		}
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

			if (handle_builtins(cmd, shell, builtins))
				exit(shell->exit_status);

			execvp(cmd->args[0], cmd->args);
			perror("execvp");
			exit(127);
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

	while (wait(&status) > 0)
        shell->exit_status = status >> 8;
    
    if (prev_pipe_read != -1)
		close(prev_pipe_read);

}



/* olde new 
void execute(t_shell *shell, t_command *cmds, t_init_builtins *builtins)
{
    t_command *cmd = cmds;
    handle_builtins(cmds, shell, builtins);
    int prev_pipe_read = -1;
    int status;
    
    while (cmd)
    {
        if (!cmd->next && handle_builtins(cmd, shell, builtins))
        {
            cmd = cmd->next;
            continue;
        }
        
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

            if (handle_builtins(cmd, shell))
            exit(shell->exit_status);
            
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
}
*/








// int check_if_builtins(char *cmd, t_init_builtins builtins)
// {
//     int i = 0;
//     int cmd_len = ft_strlen(cmd);

//     while (builtins.cmd && builtins.cmd[i])
//     {
//         int builtin_len = ft_strlen(builtins.cmd[i]);

//         if (cmd_len >= builtin_len)
//         {
//             if (strcmp(&cmd[cmd_len - builtin_len], builtins.cmd[i]) == 0)
//             {
//                 if (cmd_len == builtin_len || cmd[cmd_len - builtin_len - 1] == '/')
//                     return (1);
//             }
//         }
//         i++;
//     }
//     return (0);
// }

// void execute(t_shell *shell, t_command *cmds, t_init_builtins builtins)
// {
//     t_command *cmd = cmds;
//     int prev_pipe_read = -1;
//     int status;
    

//     while (cmd)
//     {
//         if (cmd->next && pipe(cmd->pipe) < 0)
//         {
//             perror("pipe");
//             return;
//         }

//         pid_t pid = fork();
//         if (pid == 0)
//         {
//             if (prev_pipe_read != -1)
//             {
//                 dup2(prev_pipe_read, STDIN_FILENO);
//                 close(prev_pipe_read);
//             }

//             if (cmd->next)
//             {
//                 close(cmd->pipe[0]);
//                 dup2(cmd->pipe[1], STDOUT_FILENO);
//                 close(cmd->pipe[1]);
//             }

//             handle_redirections(cmd);
//             if (handle_builtins(cmd, shell))
//             {
// 	            exit(shell->exit_status);
//             }
//             // if (check_if_builtins(cmd->args[0], builtins))
//             // {
//             //     if (chdir(cmd->args[1]) != 0)
//             //     {
//             //         perror("cd");
//             //         exit (1);
//             //     }

                
//             //     if (getcwd(path, sizeof(path)) != NULL)
//             //     {
//             //         write(1, "Now in: ", 9);
//             //         write(1, path, strlen(path));
//             //         write(1, "\n", 1);
//             //     }
//             //     else
//             //     {
//             //         perror("getcwd");
//             //     }
//             //     // printf("yes builtin found!\n");
//             //     exit(0);
//             // }
//             else
//             {
//                 execvp(cmd->args[0], cmd->args);
//                 perror("execvp");
//                 exit(EXIT_FAILURE);
//             }
//         }
//         else if (pid > 0)
//         {
//             shell->pid = pid;
//             if (prev_pipe_read != -1)
//                 close(prev_pipe_read);

//             if (cmd->next)
//             {
//                 close(cmd->pipe[1]);
//                 prev_pipe_read = cmd->pipe[0];
//             }
//         }
//         else
//         {
//             perror("fork");
//             return;
//         }

//         cmd = cmd->next;
//     }

//     while (wait(&status) > 0);
//     // shell->exit_status = WEXITSTATUS(status);
// }
