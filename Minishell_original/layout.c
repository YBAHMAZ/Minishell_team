/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:16:14 by hkhairi           #+#    #+#             */
/*   Updated: 2025/05/09 11:45:34 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"

extern int g_signal;


int	main(int argc, char **argv, char **envp)
{
	t_expand		*exp;
	t_init_builtins	*builtins = NULL;

	if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO))
		return 1;
	(void)argc;
	(void)argv;
	g_signal = 1;
	setup_signals();
	if (!init_all(&exp, &builtins, envp))
		return (1);
	handle_input_loop(exp, builtins);
	clean_exit(builtins, exp);
	return (0);
}



// int	main(int argc, char **argv, char **envp)
// {
// 	char			*input;
// 	t_init_builtins	*builtins = NULL;
// 	t_command		*cmds;
// 	t_shell	shell;
// 	t_expand *exp;
// 	(void)argc;
// 	(void)argv;

// 	setup_signals();

// 	exp = malloc(sizeof(t_expand));
// 	if (!exp)
// 		return (0);
// 	if (!init_expand(envp, exp))
// 		return (0);
// 	init_shell(&shell, exp->env);
// 	ft_init_builtins(&builtins);
// 	while (1)
// 	{
// 		char *prompt = build_prompt();
// 		input = readline(prompt);
// 		free(prompt);
// 		if (!input)
// 			break;
// 		if (input[0] == '\0')
// 		{
// 			free(input);
// 			continue;
// 		}
// 		add_history(input);
// 		if (!ft_check_error(input))
// 		{
// 			shell.exit_status = 2;
// 			continue;
// 		}
// 		if (!ft_is_separated(input))
// 		{
// 			input = ft_update_input(input);
// 			if (!input)
// 				continue;
// 		}

// 		if (!ft_main_parsing(input, &cmds, exp))
// 		{
// 			free(input);
// 			continue;
// 		}

// 		update_commands(cmds, &shell, builtins);
// 		print_command(cmds);
// 		execute(&shell, cmds, builtins, exp);
// 		free_old_shell(&shell);
// 		update_shell(&shell, exp->env);
// 		free_command_list(cmds);
// 		free(input);
// 	}
	
// 	clear_history();
// 	free_builtins(builtins);
// 	free_shell(&shell);
// 	ft_lstclear_env(&exp->env);

// 	return (0);
// }
