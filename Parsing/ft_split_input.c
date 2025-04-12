/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_input.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 11:14:20 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/12 08:30:46 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	len_word_inp(char *s, int i)
{
	int	len;

	len = 0;
	while (s[i] && (s[i] != '<'  && s[i] != '>' && s[i] != '|'))
	{
		i++;
		len++;
	}
	if (s[i] == '<'  || s[i] == '>' || s[i] == '|')
		len++;
	return (len);
}

int	count_w_inp(char *s)
{
	int	count;
	int	nb;

	count = 0;
	nb = 0;
	while (*s)
	{
		if ((*s != '<'  && *s != '>' && *s != '|') && count == 0)
		{
			count = 1;
			nb++;
		}
		else if (*s == '<'  || *s == '>' || *s == '|')
			count = 0;
		s++;
	}
	return (nb);
}

void	ft_free_arr(char **split, int i)
{
	while (i--)
		free(split[i]);
	free(split);
}

int	ft_tret_arr(char **split, char *s, int n)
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
		while (s[j] && (s[j] == '<'  || s[j] == '>' || s[j] == '|'))
			j++;
		str = malloc(len_word_inp(s, j) + 1);
		if (!str)
		{
			ft_free_arr(split, i);
			return (0);
		}
		while (s[j] && (s[j] != '<' && s[j] != '>' && s[j] != '|'))
			str[k++] = s[j++];
		if (s[j] == '<'  || s[j] == '>' || s[j] == '|')
		{
			str[k] = s[j];
			k++;
		}
		str[k] = '\0';
		split[i++] = str;
	}
	split[i] = NULL;
	return (1);
}

char	**ft_split_inp(char *s)
{
	char	**split;
	int		cw;

	if (!s)
		return (0);
	cw = count_w_inp(s);
	split = (char **)malloc((cw + 1) * sizeof(char *));
	if (!split)
		return (0);
	if (!ft_tret_arr(split, s, cw))
		return (0);
	return (split);
}

//int main()
//{
//	int i = 0;
//	char	**arr = ft_split_inp("ls -la | wc -la > test.txt");

//	while (arr[i])
//	{
//		printf("arr[%d]: %s\n", i+1, arr[i]);
//		i++;
//	}
	
//	return 0;
//}
