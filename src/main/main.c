/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:35:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/25 12:00:57 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

extern int	g_signal;

int	init_all(t_expand **exp, char **envp)
{
	*exp = malloc(sizeof(t_expand));
	if (!(*exp))
		return (0);
	if (!init_expand(envp, *exp))
		return (free(*exp), 0);
	if (!init_shell((*exp)->shell, (*exp)->env))
		return (free(*exp), 0);
	if (!ft_init_builtins(&(*exp)->builtins))
		return (free(*exp), 0);
	return (1);
}

char	*get_user_input(t_expand *exp)
{
	char	*prompt;
	char	*input;

	prompt = build_prompt(exp->shell->cwd);
	if (!prompt)
	{
		ft_print_error_command('k', "Error alocation\n", NULL);
		return (NULL);
	}
	g_signal = -1;
	input = readline(prompt);
	exp->shell->exit_status = exit__status(0, 1);
	g_signal = 1;
	free(prompt);
	return (input);
}

int	check_empty(char *str)
{
	int	i;

	i = 0;
	while (str[i] == ' ' || str[i] == '\t')
		i++;
	if (str[i] == '\0')
		return (0);
	return (1);
}

void	handle_input_loop(t_expand *exp)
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
		if (input[0] == '\0' || !check_empty(input))
		{
			free(input);
			continue ;
		}
		add_history(input);
		if (!check_return_func(input, &cmds, exp))
		{
			free(input);
			continue ;
		}
		if (!next_phase_main(cmds, exp, input))
			break ;
	}
}

void	clean_exit(t_expand *exp)
{
	rl_clear_history();
	ft_free_expand(exp);
}
