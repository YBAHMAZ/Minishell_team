/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 14:39:54 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/18 11:27:32 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	len_word(char *s, int i, char c)
{
	int	len;

	len = 0;
	while (s[i] && s[i] != c)
	{
		if (s[i] == '\'' || s[i] == '\"')
		{
			i++;
			len++;
			while (s[i] && s[i] != '\'' && s[i] != '\"')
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
	int	count;
	int	nb;

	count = 0;
	nb = 0;
	while (*s)
	{
		if (*s != c && count == 0)
		{
			if (*s == '\'' || *s == '\"')
			{
				s++;
				while (*s && *s != '\'' && *s != '\"')
					s++;
			}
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

	i = 0;
	j = 0;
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
				str[k++] = s[j++];
				while (s[j] && s[j] != '\'' && s[j] != '\"')
					str[k++] = s[j++];
				if (s[j] == '\'' || s[j] == '\"')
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

//int main()
//{
//	char c = ':';
//	char cmd[] = "/home/ybahmaz/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin";
//	char **arr = ft_split(cmd, c);
//	int	i = 0;
//	printf("count word = %d\n", count_w(cmd, c));
//	while (arr[i])
//	{
//		printf("arr[%d] = [%s]\n", i, arr[i]);
//		i++;
//	}
//}