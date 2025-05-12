/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_separated.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 14:51:59 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/05/07 10:08:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_count_inp_len(char *inp)
{
	int	len;
	int	i;

	i = 0;
	len = 0;
	while (inp[i])
	{
		if ((inp[i] == '>' && inp[i + 1] == '>') || (inp[i] == '<' && inp[i + 1] == '<'))
		{
			if (i && inp[i - 1] != ' ')
				len++;
			len += 2;
			i += 2;
			if (inp[i] != ' ')
				len++;
		}
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
		{
			if (i && inp[i - 1] != ' ')
				len++;
			len++;
			i++;
			if (inp[i] && inp[i] != ' ')
				len++;
		}
		else
		{
			i++;
			len++;
		}
	}
	return (len);
}

char	*ft_update_input(char *inp)
{
	char	*new;
	int		i;
	int		j;

	new = malloc(ft_count_inp_len(inp) + 1);
	if (!new)
		return (NULL);
	i = 0;
	j = 0; 
	while (inp[i])
	{
		if ((inp[i] == '>' && inp[i + 1] == '>') || (inp[i] == '<' && inp[i + 1] == '<'))
		{
			if (i && inp[i - 1] != ' ')
				new[j++] = ' ';
			new[j++] = inp[i++];
			new[j++] = inp[i++];
			if (inp[i] != ' ')
				new[j++] = ' ';
		}
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
		{
			if (i && inp[i - 1] != ' ')
				new[j++] = ' ';
			new[j++] = inp[i++];
			if (inp[i] && inp[i] != ' ')
				new[j++] = ' ';
		}
		else
			new[j++] = inp[i++];
	}
	return (new[j] = '\0', new);
}

int	ft_is_separated(char *inp)
{
	int	i;

	i = 0;
	while (inp[i])
	{
		if (inp[i] == '\"' || inp[i] == '\'')
		{
			i++;
			while (inp[i] && inp[i] != '\"' && inp[i] != '\'')
				i++;
		}
		if ((inp[i] == '>' && inp[i + 1] == '>') || (inp[i] == '<' && inp[i + 1] == '<'))
		{
			if ((i > 0 && inp[i - 1] != ' ') || inp[i + 2] != ' ')
				return (0);
			i++;
		}
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
		{
			if ((i > 0 && inp[i - 1] != ' ') || inp[i + 1] != ' ')
				return (0);
		}
		i++;
	}
	return (1);
}

//int main()
//{
//	char cmd[] = "ls >";
//	printf("Before: %s\n", cmd);
//	if (!ft_is_separated(cmd))
//	{
//		char *update_cmd = ft_update_inp(cmd);
//		if (update_cmd == NULL)
//			return (1);
//		printf("After : %s\n", update_cmd);
//	}
//	return 0;
//}
