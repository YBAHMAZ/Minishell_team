/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:15:44 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/17 16:40:08 by ybahmaz          ###   ########.fr       */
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

//typedef struct s_command
//{
//	char				**content;
//	int					type;
//	struct s_command	*next;
//}	t_command;

typedef struct s_command {
	char				**content;		//*	containt cmd like : {"ls", "-la", NULL}
	char				*infile;
	char				*outfile;
	int					append;			//*	if found > ------> append = 1	;	if found >> ------> append = 2
	int					pipe;			//* if found | ------> pipe = 1
	struct s_command	*next;
}	t_command;


int			ft_main_parsing(char *inp, t_command **command, char **env);
int			ft_check_error(char	*inp);
int			ft_strstr(char *haystack, char *needle);
int			ft_strcmp(char *s1, char *s2);
char		*ft_strdup(char *str);
char		*ft_strndup(char *str, int n);
int			ft_strlen(char *str);
char		**ft_split(char *s, char c);
char		**ft_split_inp(char *s);
char		*ft_strjoin(char *s1, char *s2);
int			ft_lstadd_back(t_command **lst, t_command *new);
t_command	*ft_lstnew(char **content);
void		ft_lstclear(t_command **lst);
void		ft_print_error(char *str, char c);
void		ft_free_array(char **arr);
int			ft_is_separated(char *inp);
char		*ft_update_inp(char *inp);
int			ft_valid_cmd(t_command *command);

//?	--------------------------------------------------------------------------------

#endif