/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:39:53 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/14 13:46:26 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void free_array(char **tokens)
{
    int i;

    i = 0;
    while (tokens[i])
    {
        free(tokens[i]);
        i++;
    }
    free(tokens);
}

static t_redir *parse_redirections(char **tokens, int *i)
{
    t_redir *head = NULL;
    t_redir *tail = NULL;

    while (tokens[*i])
    {
        if (strcmp(tokens[*i], "<") == 0 || strcmp(tokens[*i], ">") == 0 ||
            strcmp(tokens[*i], "<<") == 0 || strcmp(tokens[*i], ">>") == 0)
        {
            t_redir *redir = malloc(sizeof(t_redir));
            redir->type = (strcmp(tokens[*i], "<") == 0) ? 0 :
                          (strcmp(tokens[*i], "<<") == 0) ? 1 :
                          (strcmp(tokens[*i], ">") == 0) ? 2 : 3;
            (*i)++;
            redir->file = strdup(tokens[*i]);
            redir->next = NULL;

            if (!head)
                head = redir;
            else
                tail->next = redir;
            tail = redir;
        }
        else
            break;
        (*i)++;
    }
    return head;
}

static t_command *create_command(char *cmd_str)
{
    char **tokens = ft_split(cmd_str, ' ');
    t_command *cmd = malloc(sizeof(t_command));
    cmd->args = malloc(sizeof(char *) * 100); // adjust later
    cmd->fd_in = STDIN_FILENO;
    cmd->fd_out = STDOUT_FILENO;
    cmd->redirs = NULL;
    cmd->next = NULL;

    int i = 0;
    int j = 0;
    while (tokens[i])
    {
        if (strcmp(tokens[i], "<") == 0 || strcmp(tokens[i], ">") == 0 ||
            strcmp(tokens[i], "<<") == 0 || strcmp(tokens[i], ">>") == 0)
        {
            cmd->redirs = parse_redirections(tokens, &i);
        }
        else
        {
            cmd->args[j++] = strdup(tokens[i++]);
        }
    }
    cmd->args[j] = NULL;
    free_array(tokens);
    return cmd;
}

t_command *parse_input(char *input, t_shell *shell)
{
    char **cmds = ft_split(input, '|');
    t_command *head = NULL;
    t_command *tail = NULL;
    int i = 0;
    while(cmds[i])
    {
        t_command *cmd = create_command(cmds[i]);
        if (!head)
            head = cmd;
        else
            tail->next = cmd;
        tail = cmd;
        i++;
    }

    free_array(cmds);
    return head;
}
