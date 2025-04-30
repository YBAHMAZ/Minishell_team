/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:39:53 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/22 14:00:07 by hkhairi          ###   ########.fr       */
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

// Helper function to check if a character is a quote
static bool is_quote(char c)
{
    return c == '\'' || c == '"';
}

// Improved tokenizer that handles quotes
static char **tokenize_with_quotes(char *str)
{
    // This is a simplified version - you might want a more robust implementation
    char **tokens = malloc(sizeof(char *) * 100); // Adjust size as needed
    int token_count = 0;
    int i = 0;
    
    while (str[i])
    {
        // Skip whitespace
        while (str[i] && str[i] == ' ')
            i++;
        
        if (!str[i])
            break;
            
        // Handle quoted strings
        if (is_quote(str[i]))
        {
            char quote = str[i];
            int start = i + 1;
            i++;
            
            while (str[i] && str[i] != quote)
                i++;
                
            if (!str[i])
            {
                // Unclosed quote - handle error
                free_array(tokens);
                return NULL;
            }
            
            int len = i - start;
            tokens[token_count] = malloc(len + 3); // +3 for quotes and null terminator
            tokens[token_count][0] = quote;
            strncpy(tokens[token_count] + 1, str + start, len);
            tokens[token_count][len + 1] = quote;
            tokens[token_count][len + 2] = '\0';
            token_count++;
            i++;
        }
        else
        {
            // Handle regular tokens
            int start = i;
            while (str[i] && str[i] != ' ' && !is_quote(str[i]))
                i++;
                
            int len = i - start;
            tokens[token_count] = malloc(len + 1);
            strncpy(tokens[token_count], str + start, len);
            tokens[token_count][len] = '\0';
            token_count++;
        }
    }
    
    tokens[token_count] = NULL;
    return tokens;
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
            redir->type = (strcmp(tokens[*i], "<") == 0) ? REDIR_IN :
                          (strcmp(tokens[*i], "<<") == 0) ? REDIR_HEREDOC :
                          (strcmp(tokens[*i], ">") == 0) ? REDIR_OUT : REDIR_APPEND;
            (*i)++;
            redir->file = strdup(tokens[*i]); // Keep the quotes for now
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
    char **tokens = tokenize_with_quotes(cmd_str);
    if (!tokens)
        return NULL;
        
    t_command *cmd = malloc(sizeof(t_command));
    cmd->args = malloc(sizeof(char *) * 100);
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



// static void free_array(char **tokens)
// {
//     int i;

//     i = 0;
//     while (tokens[i])
//     {
//         free(tokens[i]);
//         i++;
//     }
//     free(tokens);
// }

// static t_redir *parse_redirections(char **tokens, int *i)
// {
//     t_redir *head = NULL;
//     t_redir *tail = NULL;

//     while (tokens[*i])
//     {
//         if (strcmp(tokens[*i], "<") == 0 || strcmp(tokens[*i], ">") == 0 ||
//             strcmp(tokens[*i], "<<") == 0 || strcmp(tokens[*i], ">>") == 0)
//         {
//             t_redir *redir = malloc(sizeof(t_redir));
//             redir->type = (strcmp(tokens[*i], "<") == 0) ? 0 :
//                           (strcmp(tokens[*i], "<<") == 0) ? 1 :
//                           (strcmp(tokens[*i], ">") == 0) ? 2 : 3;
//             (*i)++;
//             redir->file = strdup(tokens[*i]);
//             redir->next = NULL;

//             if (!head)
//                 head = redir;
//             else
//                 tail->next = redir;
//             tail = redir;
//         }
//         else
//             break;
//         (*i)++;
//     }
//     return head;
// }

// static t_command *create_command(char *cmd_str)
// {
//     char **tokens = ft_split(cmd_str, ' ');
//     t_command *cmd = malloc(sizeof(t_command));
//     cmd->args = malloc(sizeof(char *) * 100);
//     cmd->fd_in = STDIN_FILENO;
//     cmd->fd_out = STDOUT_FILENO;
//     cmd->redirs = NULL;
//     cmd->next = NULL;

//     int i = 0;
//     int j = 0;
//     while (tokens[i])
//     {
//         if (strcmp(tokens[i], "<") == 0 || strcmp(tokens[i], ">") == 0 ||
//             strcmp(tokens[i], "<<") == 0 || strcmp(tokens[i], ">>") == 0)
//         {
//             cmd->redirs = parse_redirections(tokens, &i);
//         }
//         else
//         {
//             cmd->args[j++] = strdup(tokens[i++]);
//         }
//     }
//     cmd->args[j] = NULL;
//     free_array(tokens);
//     return cmd;
// }

// t_command *parse_input(char *input, t_shell *shell)
// {
//     char **cmds = ft_split(input, '|');
//     t_command *head = NULL;
//     t_command *tail = NULL;
//     int i = 0;
//     while(cmds[i])
//     {
//         t_command *cmd = create_command(cmds[i]);
//         if (!head)
//             head = cmd;
//         else
//             tail->next = cmd;
//         tail = cmd;
//         i++;
//     }

//     free_array(cmds);
//     return head;
// }




