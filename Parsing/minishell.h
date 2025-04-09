/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:15:44 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/09 17:59:45 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

#include <stdlib.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

//?-----------------------------------For Parsing-----------------------------------

typedef struct s_command
{
	char				*content;		//* store like cmds
	int					type;			//* type or number of cmds
	struct s_command	*next;
}						t_command;

typedef struct s_global
{
	char	*path;		//*	content the path
	char	**arr;		//*	this for split path and store it
	t_command	*cmd;
}	t_global;

int		ft_strstr(char *haystack, char *needle);
char	*ft_strdup(char *str);
int		ft_strlen(char *str);
char	**ft_split(char *s, char c);
int		count_w(char *s, char c);
void	ft_free(char **split, int i);
char	*ft_strjoin(char *s1, char *s2);
void	ft_lstadd_back(t_command **lst, t_command *new);
t_command	*ft_lstnew(char *content);
void	ft_lstclear(t_command **lst);

//?	--------------------------------------------------------------------------------




#endif