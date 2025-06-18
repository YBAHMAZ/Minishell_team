/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_realloc_args.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 06:15:50 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/06/18 13:20:35 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	count_args(char **args, t_expand *exp, int node)
{
	int		len;
	int		i;
	int		sub;

	len = 0;
	i = -1;
	while (args[++i])
		len++;
	sub = 0;
	while (exp->new_spec && node == exp->new_spec->node)
	{
		sub++;
		i = -1;
		len += count_w(exp->new_spec->str_spec, " \t");
		exp->new_spec = exp->new_spec->next;
	}
	return (len - sub);
}

static int	cpy_split_args(char *args, char **new, int *i)
{
	char	**arr;
	int		s;
	
	arr = ft_split(args, " \t");
	if (!arr)
		return (0);
	s = -1;
	while (arr[++s])
	{
		new[*i] = ft_strdup(arr[s]);
		if (!new[*i])
			return (ft_free_array(arr), 0);	
		(*i)++;
	}
	ft_free_array(arr);
	return (1);
}

static int  copy_args(char *args, char **new, int *j, int i)
{
	if (args)
	{
		new[i] = ft_strdup(args);
		if (!new[i])
			return (ft_free_split(new, i), 0);
		(*j)++;
	}
	return (1);
}

static int	ft_filling_args(int len, t_command *cmd, t_new **spec, char **new)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < len)
	{
		if (*spec && cmd->node == (*spec)->node && j == (*spec)->index)
		{
			if (!cpy_split_args(cmd->args[j], new, &i))
				return (0);
			j++;
			*spec = (*spec)->next;
		}
		else
		{
			if (!copy_args(cmd->args[j], new, &j, i))
				return (0);
			i++;
		}
	}
	return (ft_free_array(cmd->args), new[i] = NULL, 1);
}

int	ft_realloc_args(t_command *cmd, t_expand *exp)
{
	char	**new;
	int		len;
	t_new	*spec;
	t_new	*tmp;
			
	spec = exp->new_spec;
	tmp = exp->new_spec;
	while (cmd)
	{
		len = count_args(cmd->args, exp, cmd->node);
		new = malloc(sizeof(char *) * (len + 1));
		if (!new)
			return (0);
		if (!ft_filling_args(len, cmd, &spec, new))
			return (0);
		cmd->args = new;
		cmd = cmd->next;
	}
	if (tmp)
		free_spec(tmp);
	return (1);
}



















//int	ft_realloc_args(t_command *cmd, t_expand *exp)
//{
//	char	**new;
//	int		len;
//	int		i;
//	int		j;
//	int		s;
//	t_new	*spec;
//	t_new	*tmp_spec;
	
//	// t_command *tmp = cmd;		
//	spec = exp->new_spec;
//	tmp_spec = exp->new_spec;
//	while (cmd)
//	{
//		len = count_args(cmd->args, exp, cmd->node);
//		//printf("len =  %d\n", len);
//		new = malloc(sizeof(char *) * (len + 1));
//		if (!new)
//			return (0);
//		i = 0;
//		j = 0;
//		while (i < len)
//		{
//			if (spec && cmd->node == spec->node && j == spec->index)
//			{
//				char	**arr = ft_split(cmd->args[j], " \t");
//				if (!arr)
//					return (0);
//				s = -1;
//				while (arr[++s])
//				{
//					new[i] = ft_strdup(arr[s]);
//					if (!new[i])
//						return (0);	
//					i++;
//				}
//				ft_free_array(arr);
//				j++;
//				spec = spec->next;
//			}
//			else
//			{
//				if (cmd->args[j])
//				{
//					new[i] = ft_strdup(cmd->args[j]);
//					if (!new[i])
//						return (0);
//					j++;
//				}
//				i++;
//			}
//		}
//		new[i] = NULL;
//		ft_free_array(cmd->args);
//		cmd->args = new;
//		cmd = cmd->next;
//	}
//	if (tmp_spec)
//		free_spec(tmp_spec);
//    return (1);
//}
