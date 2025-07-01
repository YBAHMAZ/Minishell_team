/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils_main.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 23:34:28 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/30 15:38:52 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_check_herdoc(t_command *cmds)
{
	int		i;
	t_redir	*r;

	i = 0;
	while (cmds)
	{
		i = 0;
		r = cmds->redirs;
		while (r)
		{
			if (cmds->redirs->type == REDIR_HEREDOC)
			{
				i++;
			}
			r = r->next;
		}
		if (i >= 17)
			return (ft_print_error('h'), 0);
		cmds = cmds->next;
	}
	return (1);
}

int	func_execute(t_command *cmds, t_init_builtins *builtins, t_expand *exp)
{
	if (!update_commands(cmds, exp->shell, builtins))
		return (3);
	if (!ft_check_herdoc(cmds))
	{
		free_command_list(&cmds, exp);
		return (2);
	}
	execute(cmds, exp);
	return (1);
}

int	check_return_func(char *input, t_command **cmds, t_expand *exp)
{
	char	*upd_inp;

	upd_inp = NULL;
	if (!ft_check_error(input))
		return (exp->shell->exit_status = 2,
			exit__status(exp->shell->exit_status, 0), 0);
	if (!ft_is_separated(input))
	{
		upd_inp = ft_update_input(input);
		if (!upd_inp)
			return (0);
		if (!ft_main_parsing(upd_inp, cmds, exp))
			return (free(upd_inp), 0);
		free(upd_inp);
	}
	else
	{
		if (!ft_main_parsing(input, cmds, exp))
			return (free(input), 0);
	}
	return (1);
}

int	next_phase_main(t_command *cmds, t_expand *exp,
		char *input)
{
	int		i;

	i = 0;
	free_old_shell(exp->shell);
	update_shell(exp->shell, exp->env);
	i = func_execute(cmds, exp->builtins, exp);
	if (2 == i || i == 3)
	{
		free(input);
		if (i == 2)
			exp->shell->exit_status = 2;
		else
			exp->shell->exit_status = 1;
		return (0);
	}
	free_command_list(&cmds, exp);
	free(input);
	return (1);
}
