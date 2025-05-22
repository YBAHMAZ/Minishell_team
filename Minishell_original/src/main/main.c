/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybahmaz <ybahmaz@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:35:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/22 11:41:50 by ybahmaz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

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

int	function_parsing(char *input, t_shell *shell)
{
	if (!ft_check_error(input))
	{
		shell->exit_status = 2;
		return (0);
	}
	return (1);
}

void	func_execute(t_command *cmds, t_init_builtins *builtins, t_expand *exp)
{
	update_commands(cmds, exp->shell, builtins);
	// print_command(cmds);
	execute(cmds, builtins, exp);
}

void	handle_input_loop(t_expand *exp, t_init_builtins *builtins)
{
	char		*input;
	char		*prompt;
	t_command	*cmds;
	char		*upd_inp;

	while (1)
	{
		upd_inp = NULL;
		prompt = build_prompt(exp->shell->cwd);
		input = readline(prompt);
		free(prompt);
		if (!input)
		{
			write(1, "\n", 1);
			break ;
		}
		if (input[0] == '\0')
		{
			free(input);
			continue ;
		}
		add_history(input);
		if (!function_parsing(input, exp->shell))
			continue ;
		if (!ft_is_separated(input))
		{
			upd_inp = ft_update_input(input);
			if (!upd_inp)
				continue ;
			if (!ft_main_parsing(upd_inp, &cmds, exp))
			{
				free(upd_inp);
				continue ;
			}
			free(upd_inp);
		}
		else
		{
			if (!ft_main_parsing(input, &cmds, exp))
			{
				free(input);
				continue ;
			}
		}
		(free_old_shell(exp->shell), update_shell(exp->shell, exp->env),
			func_execute(cmds, builtins, exp), free_command_list(cmds),
			free(input));
	}
}

void	clean_exit(t_init_builtins *builtins, t_expand *exp)
{
	clear_history();
	free_builtins(builtins);
	// free_shell(shell);
	ft_free_expand(exp);
}
