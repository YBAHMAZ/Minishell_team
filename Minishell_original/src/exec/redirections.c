/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:02:28 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/08 14:45:42 by hkhairi          ###   ########.fr       */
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

void handle_redirections(t_command *cmd, t_expand *exp)
{
    t_redir *redir = cmd->redirs;
    int i = 0;
    char *str_1;
    char *str_2;
    
    while (redir)
    {
        //char *filename = remove_quotes(strdup(redir->file));
        
        int fd;
        if (redir->type == REDIR_IN) // <
            fd = open(redir->file, O_RDONLY);
        else if (redir->type == REDIR_HEREDOC) // <<
        {
            str_1 = ft_itoa(i);
            str_2 = ft_strjoin("/home/ybahmaz/MINI/Minishell_original/tmp/heredoc_tmp", str_1);
            handle_heredoc(redir->file, str_2, cmd, exp);
            fd = open(str_2, O_RDONLY);
            //printf("file : %s\n", redir->file);
            free(str_1);
            free(str_2);
            i++;
        }
        else if (redir->type == REDIR_OUT) // >
            fd = open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        else if (redir->type == REDIR_APPEND) // >>
            fd = open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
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
        
        //free(filename);
        redir = redir->next;
    }
}
