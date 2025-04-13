/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:15:44 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/12 14:27:46 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdlib.h>
# include <signal.h>
# include <stdio.h>
# include <unistd.h>
// # include <readline/readline.h>
// # include <readline/history.h>

//?-----------------------------------For Parsing-----------------------------------
/*
*	content	:	store like cmds
*	type	:	type or number of cmds
*/
typedef struct s_command
{
	char				**content;
	int					type;
	struct s_command	*next;
}	t_command;

int			ft_check_error(char	*inp);
int			ft_strstr(char *haystack, char *needle);
int			ft_strcmp(char *s1, char *s2);
char		*ft_strdup(char *str);
int			ft_strlen(char *str);
char		**ft_split(char *s);
int			count_w(char *s);
void		ft_free(char **split, int i);
char		*ft_strjoin(char *s1, char *s2);
int			ft_lstadd_back(t_command **lst, t_command *new);
t_command	*ft_lstnew(char **content, int type);
void		ft_lstclear(t_command **lst);
void		ft_print_error(char *str, char c);
char		**ft_split_inp(char *s);

//?	--------------------------------------------------------------------------------

#endif