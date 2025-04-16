/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:39:56 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/13 10:46:08 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "../../minishell.h"
# include "../lexer/lexer.h"

typedef struct s_command
{
    char **content;   // الأوامر والمعاملات
    int type;
    char *outfile;    // ملف الإخراج إذا وُجد
    int append;       // هل الإخراج هو >> أم >؟
    struct s_command *next;
} t_command;

t_command *parser(t_token *tokens);

#endif

