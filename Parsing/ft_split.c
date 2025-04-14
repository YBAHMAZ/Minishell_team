/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 14:39:54 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/14 14:27:35 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	len_word(char *s, int i)
{
	int	len;

	len = 0;
	while (s[i] && s[i] != '<'  && s[i] != '>' && s[i] != '|' && s[i] != ' ')
	{
		i++;
		len++;
	}
	return (len);
}

int	count_w(char *s)
{
	int	c;
	int	nb;

	c = 0;
	nb = 0;
	while (*s)
	{
		if (*s != '<'  && *s != '>' && *s != '|' && *s != ' ' && c == 0)
		{
			c = 1;
			nb++;
		}
		else if (*s == '<'  || *s == '>' || *s == '|' || *s == ' ')
			c = 0;
		s++;
	}
	return (nb);
}

void	ft_free(char **split, int i)
{
	while (i--)
		free(split[i]);
	free(split);
}

int	ft_tret(char **split, char *s, int n)
{
	int		i;
	int		j;
	int		k;
	char	*str;

	i = 0;
	j = 0;
	while (i < n)
	{
		k = 0;
		while (s[j] &&(s[j] == '<'  || s[j] == '>' || s[j] == '|' || s[j] == ' '))
			j++;
		str = malloc(len_word(s, j) + 1);
		if (!str)
		{
			ft_free(split, i);
			return (0);
		}
		while (s[j] && s[j] != '<' && s[j] != '>' && s[j] != '|' && s[j] != ' ')
			str[k++] = s[j++];
		str[k] = '\0';
		split[i++] = str;
	}
	split[i] = NULL;
	return (1);
}

char	**ft_split(char *s)
{
	char	**split;
	int		cw;

	if (!s)
		return (0);
	cw = count_w(s);
	split = malloc((cw + 1) * sizeof(char *));
	if (!split)
		return (0);
	if (!ft_tret(split, s, cw))
		return (0);
	return (split);
}
