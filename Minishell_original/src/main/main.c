/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:35:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/06 00:01:13 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

extern int	g_signal;

int	init_all(t_expand **exp, t_init_builtins **builtins, char **envp)
{
	*exp = malloc(sizeof(t_expand));
	if (!(*exp))
		return (0);
	if (!init_expand(envp, *exp))
		return (free(*exp), 0);
	init_shell((*exp)->shell, (*exp)->env);
	ft_init_builtins(builtins);
	return (1);
}

char	*get_user_input(t_expand *exp)
{
	char	*prompt;
	char	*input;

	prompt = build_prompt(exp->shell->cwd);
	g_signal = -1;
	input = readline(prompt);
	exp->shell->exit_status = exit__status(0, 1);
	g_signal = 1;
	free(prompt);
	return (input);
}

void	handle_input_loop(t_expand *exp, t_init_builtins *builtins)
{
	char		*input;
	t_command	*cmds;

	while (1)
	{
		input = get_user_input(exp);
		if (!input)
		{
			write(1, "exit\n", 5);
			break ;
		}
		if (input[0] == '\0')
		{
			free(input);
			continue ;
		}
		add_history(input);
		if (!check_return_func(input, &cmds, exp))
			continue ;
		if (!next_phase_main(cmds, exp, builtins, input))
			break ;
	}
}

void	clean_exit(t_init_builtins *builtins, t_expand *exp)
{
	clear_history();
	free_builtins(builtins);
	ft_free_expand(exp);
}
