/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 14:39:54 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/07 10:08:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	len_word(char *s, int i, char c)
{
	int		len;
	char	q;

	len = 0;
	q = 0;
	while (s[i] && s[i] != c)
	{
		if (s[i] == '\'' || s[i] == '\"')
		{
			q = s[i];
			i++;
			len++;
			while (s[i] && s[i] != q)
			{
				len++;
				i++;
			}
		}
		else
		{
			i++;
			len++;
		}
	}
	return (len);
}

int	count_w(char *s, char c)
{
	int		count;
	int		nb;
	char	q;

	count = 0;
	nb = 0;
	q = 0;
	while (*s)
	{
		if (*s == '\'' || *s == '\"')
		{
			q = *s;
			s++;
			while (*s && *s != q)
					s++;
		}
		if (*s != c && count == 0)
		{
			count = 1;
			nb++;
		}
		else if (*s == c)
			count = 0;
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

int	ft_tret(char **split, char *s, char c, int n)
{
	int		i;
	int		j;
	int		k;
	char	*str;
	char	q;

	i = 0;
	j = 0;
	q = 0;
	while (i < n)
	{
		k = 0;
		while (s[j] && s[j] == c)
			j++;
		str = (char *)malloc(len_word(s, j, c) + 1);
		if (!str)
		{
			ft_free(split, i);
			return (0);
		}
		while (s[j] && s[j] != c)
		{
			if (s[j] == '\'' || s[j] == '\"')
			{
				q = s[j];
				str[k++] = s[j++];
				while (s[j] && s[j] != q)
					str[k++] = s[j++];
				if (s[j] == q)
					str[k++] = s[j++];
			}
			else
				str[k++] = s[j++];
		}
		str[k] = '\0';
		split[i++] = str;
	}
	split[i] = NULL;
	return (1);
}

char	**ft_split(char *s, char c)
{
	char	**split;
	int		cw;

	if (!s)
		return (0);
	cw = count_w(s, c);
	split = (char **)malloc((cw + 1) * sizeof(char *));
	if (!split)
		return (0);
	if (!ft_tret(split, s, c, cw))
		return (0);
	return (split);
}

// int main()
// {
// 	char c = ' ';
// 	char cmd[] = "ls >";
// 	char **arr = ft_split(cmd, c);
// 	int	i = 0;
// 	printf("count word = %d\n", count_w(cmd, c));
// 	while (arr[i])
// 	{
// 		printf("arr[%d] = [%s]\n", i, arr[i]);
// 		i++;
// 	}
// }