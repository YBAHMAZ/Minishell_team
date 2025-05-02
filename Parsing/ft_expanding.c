/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expanding.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 06:24:49 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/26 18:21:00 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	ft_is_env_var(char *var)
{
	int	i;

	i = 0;
	while (var[i])
	{
		if (var[i] == '$')	//*	if n is equal 0 must expand, if doesn't mustn't expand
			return (1);
		i++;
	}
	return (0);
}

int	ft_count_length(char *var, char *value)
{
	int	i;
	int len;

	len = 0;
	i = 0;
	while (var[i] && var[i] != '$')
	{
		len++;
		i++;
	}
	len += ft_strlen(value);
	return (len);
}

//char	*ft_replace_it(char *var, t_env *env)
//{
//	t_expand	exp;
//	int		i = 0;
//	int		j;
//	int		k = 0;
//	char	*new;
//	t_env	*tmp = env;

//	new = malloc(1000);
//	if (!new)
//		return (NULL);
//	exp.env = env;
//	exp.head = env;
//	exp.i = 0;
//	exp.k = 0;
//	while (var[i])
//	{
//		if ((var[i] == '$' && var[i + 1] == '\"') || (var[i] == '$' && var[i + 1] == '\''))
//			i++;
//		if (var[i] == '\'')
//		{
//			new[k++] = var[i++];
//			while (var[i] && var[i] != '\'')
//				new[k++] = var[i++];
//			if (var[i] == '\'')
//				new[k++] = var[i++];
//		}
//		else if (var[i] == '\"')
//		{
//			new[k++] = var[i++];
//			while (var[i] && var[i] != '\"')
//			{
//				if (var[i] == '$' && var[i + 1] == '$')
//					i += 2;
//				else if (var[i] == '$' && var[i + 1] != '\"' && var[i + 1] != '\'')
//				{
//					i++;
//					j = 0;
//					while (var[i + j] && var[i + j] != '$' && var[i + j] != ' ' && var[i + j] != '\"' && var[i + j] != '\'')
//						j++;
//					while (env)
//					{
//						if (ft_strncmp(var + i, env->key, j))
//							break;
//						env = env->next;
//					}
//					i += j;
//					j = 0;
//					while (env && env->value[j])
//						new[k++] = env->value[j++];
//					env = tmp;
//				}
//				else
//					new[k++] = var[i++];
//			}
//			if (var[i] == '\"')
//				new[k++] = var[i++];
//		}
//		else
//		{
//			if (var[i] == '$' && var[i + 1] == '$')
//				i += 2;
//			else if (var[i] == '$' && var[i + 1])
//			{
//				i++;
//				j = 0;
//				while (var[i + j] && var[i + j] != '$' && var[i + j] != ' ' && var[i + j] != '\"' && var[i + j] != '\'')
//					j++;
//				while (env)
//				{
//					if (ft_strncmp(var + i, env->key, j))
//						break;
//					env = env->next;
//				}
//				i += j;
//				j = 0;
//				while (env && env->value[j])
//					new[k++] = env->value[j++];
//				env = tmp;
//			}
//			else
//				new[k++] = var[i++];
//		}
//	}
//	return (new[k] = '\0', free(var), new);
//}

void	ft_single_quote(t_expand *exp, char *var)
{
	exp->new[exp->k++] = var[exp->i++];
	while (var[exp->i] && var[exp->i] != '\'')
		exp->new[exp->k++] = var[exp->i++];
	if (var[exp->i] == '\'')
		exp->new[exp->k++] = var[exp->i++];
}

void	ft_extract_env_value(t_expand *exp, char *var)
{
	int	j;
	int	l;

	exp->i++;
	j = 0;
	while (var[exp->i + j] && var[exp->i + j] != '$' && var[exp->i + j] != ' '
		&& var[exp->i + j] != '\"' && var[exp->i + j] != '\'')
		j++;
	while (exp->env)
	{
		if (ft_strncmp(var + exp->i, exp->env->key, j))
		{
			l = 0;
			while (exp->env->value[l])
				exp->new[exp->k++] = exp->env->value[l++];
			exp->env = exp->head;
			break;
		}
		exp->env = exp->env->next;
	}
	exp->i += j;
}

void	ft_double_quote(t_expand *exp, char *var)
{
	exp->new[exp->k++] = var[exp->i++];
	while (var[exp->i] && var[exp->i] != '\"')
	{
		if (var[exp->i] == '$' && var[exp->i + 1] == '$')
			exp->i += 2;
		else if (var[exp->i] == '$' && var[exp->i + 1] != '\"' && var[exp->i + 1] != '\'')
			ft_extract_env_value(exp, var);
		else
			exp->new[exp->k++] = var[exp->i++];
	}
	if (var[exp->i] == '\"')
		exp->new[exp->k++] = var[exp->i++];
}

void	ft_unquote(t_expand *exp, char *var)
{
	if (var[exp->i] == '$' && var[exp->i + 1] == '$')
		exp->i += 2;
	else if (var[exp->i] == '$' && var[exp->i + 1])
		ft_extract_env_value(exp, var);
	else
		exp->new[exp->k++] = var[exp->i++];
}

char	*ft_replace_it(char *var, t_env *env)
{
	t_expand	exp;

	exp.new = malloc(1000);
	if (!exp.new)
		return (NULL);
	exp.env = env;
	exp.head = env;
	exp.i = 0;
	exp.k = 0;
	while (var[exp.i])
	{
		if ((var[exp.i] == '$' && var[exp.i + 1] == '\"')
			|| (var[exp.i] == '$' && var[exp.i + 1] == '\''))
			exp.i++;
		if (var[exp.i] == '\'')
			ft_single_quote(&exp, var);
		else if (var[exp.i] == '\"')
			ft_double_quote(&exp, var);
		else
			ft_unquote(&exp, var);
	}
	return (exp.new[exp.k] = '\0', free(var), exp.new);
}

int	ft_expanding(t_command *cmd, t_env *env)
{
	int	i;

	while (cmd)
	{
		i = 0;
		while (cmd->content[i])
		{
			if (ft_is_env_var(cmd->content[i]))
			{
				cmd->content[i] = ft_replace_it(cmd->content[i], env);
				if (!cmd->content[i])
					return (1);
			}
			i++;	
		}
		cmd = cmd->next;
	}
	return (1);
}
