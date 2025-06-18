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

void	free_shell(t_shell *shell)
{
	int	i;

	i = 0;
	if (!shell)
		return ;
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
		i = -1;
		while (shell->path[++i])
			free(shell->path[i]);
		free(shell->path);
	}
	(free(shell->pid), free(shell));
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

void	free_builtins(t_init_builtins *builtins)
{
	t_init_builtins	*tmp;

	while (builtins)
	{
		tmp = builtins->next;
		free(builtins);
		builtins = tmp;
	}
}

void	ft_free_expand(t_expand *exp)
{
	if (!exp)
		return ;
	if (exp->delimiter)
		free(exp->delimiter);
	if (exp->env)
		ft_lstclear_env(&exp->env);
	if (exp->shell)
		free_shell(exp->shell);
	if (exp->builtins)
		free_builtins(exp->builtins);
	(free(exp), exp = NULL);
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
