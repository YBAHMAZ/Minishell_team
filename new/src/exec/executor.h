/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:51:01 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/11 20:16:47 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
# define EXECUTOR_H

# include "../../minishell.h"
# include "../parser/parser.h"

typedef struct s_global
{
    char *path;   // محتويات المسار (PATH)
    char **arr;   // مصفوفة من المسارات بعد تقسيم PATH
} t_global;

void execute_command(t_command *commands, t_global *glob, char **envp);
void redirect_output(char *filename, int append);


#endif
