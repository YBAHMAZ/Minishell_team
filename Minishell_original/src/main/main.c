/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:35:27 by hkhairi           #+#    #+#             */
/*   Updated: 2025/06/14 20:05:07 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

extern int	g_signal;

void print_command(t_command *cmd)
{
    int i = 0;
    while (cmd)
    {
        printf(" - Command:\n");
		i = 0;
        while (cmd->args && cmd->args[i])
        {
			//if (cmd->args[i][0] == '\0')
			//	printf("is it\n");
            printf("  args[%d]: %s\n", i, cmd->args[i]);
            i++;
        }
		i = 0;
		printf(" - New Command: \n");
		while (cmd->new_arg && cmd->new_arg[i])
        {
            printf("  args[%d]: %s\n", i, cmd->new_arg[i]);
            i++;
        }
		printf(" - Expand: \n");
		i = 0;
		while (cmd->str_spec && cmd->str_spec[i])
        {
            printf("  args[%d]: %s\n", i, cmd->str_spec[i]);
            i++;
        }
		t_redir *r = cmd->redirs;
        while (r)
        {
            printf("  redir: type=%d, file=[%s], aimbeg = %d\n", r->type, r->file, r->is_aimbeg);
            r = r->next;
        }
        cmd = cmd->next;
    }
}

int	init_all(t_expand **exp, char **envp)
{
	*exp = malloc(sizeof(t_expand));
	if (!(*exp))
		return (0);
	if (!init_expand(envp, *exp))
		return (free(*exp), 0);
	init_shell((*exp)->shell, (*exp)->env);
	ft_init_builtins(&(*exp)->builtins);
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
		if (input[0] == '\0')
		{
			free(input);
			continue ;
		}
		add_history(input);
		if (!check_return_func(input, &cmds, exp))
			continue ;
		if (!next_phase_main(cmds, exp, input))
			break ;
	}
}

void	clean_exit(t_expand *exp)
{
	clear_history();
	free_builtins(exp->builtins);
	ft_free_expand(exp);
}
