/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 17:02:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/11 20:15:52 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

int	is_number(char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (!str || str[0] == '\0')
		return (0);
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		while (str[i] == ' ' || str[i] == '\t')
		{
			j = 1;
			i++;
		}
		if (str[i] == '\0')
			break ;
		if (!ft_isdigit(str[i]) || j == 1)
			return (0);
		i++;
	}
	return (1);
}

void	clear_recoures(t_expand *exp, t_command *cmds)
{
	(free_command_list(&cmds, exp), cleanup_heredocs(exp->shell),
		ft_free_expand(exp), rl_clear_history());
}

int	builtin_exit(char **args, t_shell *shell, t_expand *exp, t_command *cmds)
{
	long long	status;

	(void)shell;
	if (shell->prev_pipe_read == -1 && !cmds->next)
		write(2, "exit\n", 5);
	if (args[1])
	{
		if (!is_number(args[1]) || ft_strtoll(args[1], &status))
			return (write(2, " numeric argument required\n", 27),
				clear_recoures(exp, cmds), exit(2), 0);
		else if (args[2])
			return (write(2, " too many arguments\n", 20), 1);
		else
			return (clear_recoures(exp, cmds),
				exit((unsigned char)status), 0);
	}
	if (exp->shell->saved_stdin != -1)
		close(exp->shell->saved_stdin);
	if (exp->shell->saved_stdout != -1)
		close(exp->shell->saved_stdout);
	if (shell->prev_pipe_read == -1 && !cmds->next)
		(clear_recoures(exp, cmds), exit(0));
	return (0);
}
