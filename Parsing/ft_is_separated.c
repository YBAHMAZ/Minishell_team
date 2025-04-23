/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_is_separated.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 14:51:59 by ybahmaz           #+#    #+#             */
/*   Updated: 2025/04/23 12:02:32 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

char	*ft_update_input(char *inp)
{
	char	*new;
	int		i;
	int		j;

	new = malloc(ft_strlen(inp) * 3 + 1);
	if (!new)
		return (NULL);
	i = 0;
	j = 0; 
	while (inp[i])
	{
		// if (inp[i] == '\"' || inp[i] == '\'')
		// 	i++;
		if ((inp[i] == '>' && inp[i + 1] == '>') || (inp[i] == '<' && inp[i + 1] == '<'))
		{
			new[j++] = ' ';
			new[j++] = inp[i++];
			new[j++] = inp[i++];
			new[j++] = ' ';
		}
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
		{
			new[j++] = ' ';
			new[j++] = inp[i++];
			new[j++] = ' ';
		}
		else
			new[j++] = inp[i++];
	}
	new[j] = '\0';
	//free(inp);
	return (new);
	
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
			{
				if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
					i++;
				else
					i++;
			}
		}
		if ((inp[i] == '>' && inp[i + 1] == '>') || (inp[i] == '<' && inp[i + 1] == '<'))
		{
			if (inp[i - 1] != ' ' || inp[i + 2] != ' ')
				return (0);
			i++;
		}
		else if (inp[i] == '>' || inp[i] == '<' || inp[i] == '|')
		{
			if (inp[i - 1] != ' ' || inp[i + 1] != ' ')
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
