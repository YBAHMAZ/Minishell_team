/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtoll.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/15 19:52:04 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/15 20:18:58 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	skip_spaces(const char *str, int *i)
{
	while (str[*i] == ' ' || (str[*i] >= 9 && str[*i] <= 13))
		(*i)++;
	return (*i);
}

static int	get_sign(const char *str, int *i)
{
	int	sign;

	sign = 1;
	if (str[*i] == '-' || str[*i] == '+')
	{
		if (str[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

static int	is_overflow(long long result, int digit, int sign)
{
	if (sign == 1 && (result > (LLONG_MAX - digit) / 10))
		return (1);
	if (sign == -1 && (result > (-(LLONG_MIN + digit)) / 10))
		return (1);
	return (0);
}

static int	parse_digits(const char *str, int *i, long long *res, int sign)
{
	int	digit;

	*res = 0;
	while (ft_isdigit(str[*i]))
	{
		digit = str[*i] - '0';
		if (is_overflow(*res, digit, sign))
			return (1);
		*res = *res * 10 + digit;
		(*i)++;
	}
	return (0);
}

int	ft_strtoll(const char *str, long long *out)
{
	int			i;
	int			sign;
	long long	result;

	i = 0;
	skip_spaces(str, &i);
	sign = get_sign(str, &i);
	if (!ft_isdigit(str[i]))
		return (1);
	if (parse_digits(str, &i, &result, sign))
		return (1);
	if (str[i] != '\0')
		return (1);
	*out = result * sign;
	return (0);
}
