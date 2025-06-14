/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_minishell.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 15:06:30 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/03 15:15:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void free_shell(t_shell *shell)
{
	int i = 0;
	if (!shell)
		return;
	if (shell->cwd)
		free(shell->cwd);
	if (shell->env)
	{
		while (shell->env[i])
    	{
		    free(shell->env[i]);
    	    i++;
    	}
    	free(shell->env);
	}
	if (shell->path)
	{
		i = 0;
		while  (shell->path[i])
		{
			free(shell->path[i]);
			i++;
		}
		free(shell->path);
	}
	free(shell->pid);
	shell->pid = NULL;
	free(shell);
}

void	ft_lstclear_env(t_env **lst)
{
	t_env	*tmp;

	tmp = *lst;
	while (tmp)
	{
		free(tmp->key);
		free(tmp->value);
		tmp = (*lst)->next;
		free(*lst);
		*lst = tmp;
	}
}

void	ft_free_expand(t_expand *exp)
{
	if (!exp)
		return;
	if (exp->delimiter)
		free(exp->delimiter);
	if (exp->env)
		ft_lstclear_env(&exp->env);
	if (exp->shell)
		free_shell(exp->shell);
	(free(exp), exp = NULL);
}

void free_redirs(t_redir *redir)
{
	t_redir *tmp;
	while (redir)
	{
		tmp = redir->next;
		free(redir->file);
		free(redir);
		redir = tmp;
	}
}

void	free_spec(t_new *spec)
{
	t_new	*tmp;

	while (spec)
	{
		tmp = spec->next;
		if (spec->str_spec)
		{
			free(spec->str_spec);
			spec->str_spec = NULL;
		}
		free(spec);
		spec = tmp;
	}
}

void free_command_list(t_command **cmd, t_expand *exp)
{
	t_command	*tmp;

	(void)exp;
	tmp = *cmd;
	while (tmp)
	{
		//if (tmp->type_spec == 1)
		//{
		//	//printf("is it\n");
		//	ft_free_array(tmp->str_spec);
		//free_spec(exp->spec);
		//}


		// ------>
		if (tmp->args)
			ft_free_array(tmp->args);
		if (tmp->new_arg)
			ft_free_array(tmp->new_arg);
		if (tmp->full_path)
			free(tmp->full_path);
		free_redirs(tmp->redirs);
		tmp = (*cmd)->next;
		free(*cmd);
		*cmd = tmp;
	}
}

void free_builtins(t_init_builtins *builtins)
{
	t_init_builtins *tmp;
	while (builtins)
	{
		tmp = builtins->next;
		// free(builtins->name);
		free(builtins);
		builtins = tmp;
	}
}

// -------------------------------------- end 