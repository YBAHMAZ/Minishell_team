/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 13:10:17 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/10 11:32:48 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"



int	parse_redirections(t_redir **redir, char **token, int *i)
{
	t_redir_type	type;

	if (ft_strcmp(token[*i], ">"))
		type = REDIR_OUT;
	else if (ft_strcmp(token[*i], "<"))
		type = REDIR_IN;
	else if (ft_strcmp(token[*i], ">>"))
		type = REDIR_APPEND;
	else if (ft_strcmp(token[*i], "<<"))
		type = REDIR_HEREDOC;
	(*i)++;
	if (!token[*i])
		return (0);
	if (!ft_lstadd_back_redir(redir, ft_lstnew_redir(token[*i], type)))
		return (0);
	return (1);
}

int	count_arr(char **token)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (token[i])
	{
		if (ft_strcmp(token[i], ">") || ft_strcmp(token[i], ">>")
			|| ft_strcmp(token[i], "<") || ft_strcmp(token[i], "<<"))
			i += 2;
		else
		{
			n++;
			i++;
		}
	}
	return (n);
}

int	ft_main_parsing(char *inp, t_command **command_list, t_expand *exp, t_shell *shell)
{
	t_command 	*tmp;
	t_command 	*cmd;
	char		**arr;
	char		**token;
	int			i;
	int			j;
	int			k;

	*command_list = NULL;
	i = 0;
	arr = ft_split(inp, "|");
	if (!arr)
		return (0);
	//*	Filling Part_______________________________________
	while (arr[i])
	{
		token = ft_split(arr[i], " \t");
		if (!token)
			return (ft_free_array(arr), ft_lstclear_cmd(command_list), 0);	//!	__________LEAKS____________
		cmd = malloc(sizeof(t_command));
		if (!cmd)
			return (ft_free_array(arr), ft_free_array(token), ft_lstclear_cmd(command_list), 0);
		cmd->next = NULL;
		cmd->redirs = NULL;
		cmd->new_arg = NULL;
		cmd->str_spec = NULL;
		cmd->type_spec = 0;
		cmd->fd_in = STDIN_FILENO;
		cmd->fd_out = STDOUT_FILENO;
		cmd->args = malloc(sizeof(char *) * (count_arr(token) + 1));
		if (!cmd->args)
			return (ft_free_array(token), ft_free_array(arr), ft_lstclear_cmd(command_list), 0);	//!	__________LEAKS____________
		j = 0;
		k = 0;
		while (token[j])
		{
			if (ft_strcmp(token[j], ">") || ft_strcmp(token[j], ">>")
				|| ft_strcmp(token[j], "<") || ft_strcmp(token[j], "<<"))
			{
				if (!parse_redirections(&cmd->redirs, token, &j))
					return (ft_free_array(token), ft_free_array(arr), ft_lstclear_cmd(command_list), 0);
			}
			else
			{
				cmd->args[k] = ft_strdup(token[j]);
				if (!cmd->args[k])
					return (ft_free_array(token), ft_free_array(arr), ft_lstclear_cmd(command_list), 0);
				k++;
			}
			j++;
		}
		cmd->args[k] = NULL;
		if (!ft_lstadd_back_command(command_list, cmd))
			return (ft_free_array(token), ft_free_array(arr), ft_lstclear_cmd(command_list), 0);	//!______________LEAKS______________
		i++;
		ft_free_array(token);
	}
	tmp = *command_list;

	//*	Expending Part________________________________________
	if (!ft_expanding(*command_list, exp, 0, NULL, shell))
		return (ft_free_array(arr), ft_lstclear_cmd(command_list), 0);	//!_____________LEAKS___________________


	//*	if found quotes in args should skip it_________________________________
	if (!ft_valid_cmd(tmp))
		return (ft_free_array(arr), ft_lstclear_cmd(command_list), 0);	//!______________LEAKS________________


	
	//* Builtins Part : export_____________________________________
	// ft_built_export(tmp, env);


	//*	Builtins Part : unset______________________________________
	//ft_built_unset(tmp->args, NULL, &exp->env);

	//?___________________________PRINT____________________________
	// i = 1;
    // while (tmp)
    // {
    //     printf("\n\033[1;37m|______________________NODE %d_________________________|\n\n", i);
	// 	j = 0;
    //     while (tmp->args[j])
    //     {
    //         printf("\033[1;32margs[%d]: \033[1;33m[%s]    ", j, tmp->args[j]);
    //         j++;
    //     }
	// 	printf("\n");
    //     t_redir *r = tmp->redirs;
    //     while (r)
    //     {
    //         printf("\033[1;36mredir: type = %d, file = [%s]\n", r->type, r->file);
    //         r = r->next;
    //     }
    //     tmp = tmp->next;
	// 	i++;
    // }

	//*	free and clean everything____________________________________
	ft_free_array(arr);
	// ft_lstclear_cmd(command_list);
	return (1);
}





// int main(int ac, char **av, char **env)
// {
// 	t_command	*cmd;
// 	char		*inp;
// 	t_env		*env_var;
// 	char		*upd_inp;
// 	int	i;

// 	env_var = NULL;
// 	i = 0;
// 	while(env[i])
// 	{
// 		if (!ft_lstadd_back_env(&env_var, ft_lstnew_env(env[i])))
// 			return (ft_lstclear_env(&env_var), 1);	//!______________LEAKS______________
// 		i++;
// 	}
// 	(void)ac;
// 	(void)av;
// 	cmd = NULL;
// 	while (1)
// 	{
// 		upd_inp = NULL;
// 		inp = readline("\033[1;31m MINISHELL \033[1;34m>_  \033[0m");
// 		if (!inp)
// 			return (ft_lstclear_env(&env_var), 0);
// 		if (!inp[0])
// 			continue;
// 		add_history(inp);
 		//if (!ft_check_error(inp))
// 			continue;
// 		if (!ft_is_token_valid(inp))
// 			continue;
// 		if (!ft_is_separated(inp))
// 		{
// 			upd_inp = ft_update_input(inp);
// 			if (!upd_inp)
// 				continue;
// 			printf("\nAfter separated : [%s]\n\n", upd_inp);
// 			if (!ft_main_parsing(upd_inp, &cmd, env_var))
// 			{
// 				free(upd_inp);
// 				continue;
// 			}
// 			free(upd_inp);
// 		}
// 		if (!upd_inp && !ft_main_parsing(inp, &cmd, env_var))
// 			continue;
// 	}
// 	return(0);
// }
