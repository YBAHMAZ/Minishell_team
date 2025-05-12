// #include "./minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <readline/readline.h>
#include <readline/history.h>



static void	ft_freeup(char **strs, int i)
{
	while (i-- > 0)
	{
		free(strs[i]);
	}
	free(strs);
}

static int	ft_wordcount(char *str, char c)
{
	int	i;
	int	word;

	i = 0;
	word = 0;
	while (str[i] != '\0')
	{
		if (str[i] != c)
		{
			word++;
			while (str[i] != c && str[i] != '\0')
				i++;
			if (str[i] == '\0')
				return (word);
		}
		i++;
	}
	return (word);
}

static void	ft_strcpy(char *word, char *str, char c, int j)
{
	int	i;

	i = 0;
	while (str[j] != '\0' && str[j] == c)
		j++;
	while (str[j + i] != c && str[j + i] != '\0')
	{
		word[i] = str[j + i];
		i++;
	}
	word[i] = '\0';
}

static char	*ft_stralloc(char *str, char c, int *k)
{
	char	*word;
	int		start;
	int		len;

	start = *k;
	len = 0;
	while (str[*k] && str[*k] == c)
		(*k)++;
	start = *k;
	while (str[*k] && str[*k] != c)
	{
		len++;
		(*k)++;
	}
	word = (char *)malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	ft_strcpy(word, str, c, start);
	return (word);
}

char	**ft_split(char *str, char c)
{
	char	**strs;
	int		i;
	int		j;
	int		pos;

	if (str == NULL)
		return (NULL);
	i = 0;
	pos = 0;
	j = ft_wordcount((char *)str, c);
	strs = (char **)malloc(sizeof(char *) * (j + 1));
	if (!strs)
		return (NULL);
	while (i < j)
	{
		strs[i] = ft_stralloc((char *)str, c, &pos);
		if (!strs[i])
		{
			ft_freeup(strs, i);
			return (NULL);
		}
		i++;
	}
	strs[j] = NULL;
	return (strs);
}
/*** ENUMS ***/
typedef enum e_redir_type
{
    REDIR_IN,
    REDIR_OUT,
    REDIR_APPEND,
    REDIR_HEREDOC
}   t_redir_type;

/*** STRUCTURES ***/
typedef struct s_redir
{
    char            *file;
    t_redir_type    type;
    struct s_redir *next;
} t_redir;

typedef struct s_command
{
    char    **args;
    int     fd_in;
    int     fd_out;
    int     pipe[2];
    t_redir *redirs;
    struct s_command *next;
} t_command;

typedef struct s_shell
{
    char    **env;
    int     exit_status;
    int     heredoc_fd;
    pid_t   pid;
    char **path;
} t_shell;

char *strip_quotes(char *str)
{
    size_t len = strlen(str);
    if ((str[0] == '"' && str[len - 1] == '"') || (str[0] == '\'' && str[len - 1] == '\''))
    {
        str[len - 1] = '\0';
        return strdup(str + 1);
    }
    return strdup(str);
}

/*** SIGNAL HANDLER ***/
void handle_signal(int signo)
{
    (void)signo;
    write(1, "\n", 1);
}

/*** HELPERS ***/
static void free_array(char **tokens)
{
    int i = 0;
    while (tokens[i])
        free(tokens[i++]);
    free(tokens);
}

static t_redir *parse_redirections(char **tokens, int *i)
{
    t_redir *head = NULL;
    t_redir *tail = NULL;

    while (tokens[*i])
    {
        if (strcmp(tokens[*i], "<") == 0 || strcmp(tokens[*i], ">") == 0 ||
            strcmp(tokens[*i], "<<") == 0 || strcmp(tokens[*i], ">>") == 0)
        {
            t_redir *redir = malloc(sizeof(t_redir));
            if (!redir)
                return NULL;

            redir->type = (strcmp(tokens[*i], "<") == 0) ? REDIR_IN :
                          (strcmp(tokens[*i], "<<") == 0) ? REDIR_HEREDOC :
                          (strcmp(tokens[*i], ">") == 0) ? REDIR_OUT : REDIR_APPEND;

            (*i)++;
            if (!tokens[*i])
                break;

            redir->file = strip_quotes(tokens[*i]);
            redir->next = NULL;

            if (!head)
                head = redir;
            else
                tail->next = redir;
            tail = redir;
        }
        else
            break;
        (*i)++;
    }
    return head;
}

static t_command *create_command(char *cmd_str)
{
    char **tokens = ft_split(cmd_str, ' ');
    t_command *cmd = malloc(sizeof(t_command));
    if (!cmd)
        return NULL;

    cmd->args = malloc(sizeof(char *) * 100); // adjust later
    cmd->fd_in = STDIN_FILENO;
    cmd->fd_out = STDOUT_FILENO;
    cmd->pipe[0] = -1;
    cmd->pipe[1] = -1;
    cmd->redirs = NULL;
    cmd->next = NULL;

    int i = 0;
    int j = 0;
    while (tokens[i])
    {
        if (strcmp(tokens[i], "<") == 0 || strcmp(tokens[i], ">") == 0 ||
            strcmp(tokens[i], "<<") == 0 || strcmp(tokens[i], ">>") == 0)
        {
            t_redir *new_redirs = parse_redirections(tokens, &i);
            if (!cmd->redirs)
                cmd->redirs = new_redirs;
            else
            {
                t_redir *last = cmd->redirs;
                while (last->next)
                    last = last->next;
                last->next = new_redirs;
            }
        }
        else
        {
            cmd->args[j++] = strdup(tokens[i++]);
        }
    }
    cmd->args[j] = NULL;
    free_array(tokens);
    return cmd;
}

t_command *parse_input(char *input, t_shell *shell)
{
    (void)shell;
    char **cmds = ft_split(input, '|');
    t_command *head = NULL;
    t_command *tail = NULL;
    int i = 0;

    while(cmds[i])
    {
        t_command *cmd = create_command(cmds[i]);
        if (!head)
            head = cmd;
        else
            tail->next = cmd;
        tail = cmd;
        i++;
    }

    free_array(cmds);
    return head;
}

/*** DEBUG PRINT ***/
void print_command(t_command *cmds)
{
    int i = 0;
    while (cmds)
    {
        printf("Command #%d:\n", i++);
        for (int j = 0; cmds->args && cmds->args[j]; j++)
            printf("  Arg: %s\n", cmds->args[j]);

        t_redir *r = cmds->redirs;
        while (r)
        {
            const char *type_str =
                (r->type == REDIR_IN) ? "<" :
                (r->type == REDIR_OUT) ? ">" :
                (r->type == REDIR_APPEND) ? ">>" : "<<";
            printf("  Redirection: type=%s, file=%s\n", type_str, r->file);
            r = r->next;
        }
        cmds = cmds->next;
    }
}

/*** MAIN ***/
int main(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;
    char *input;
    t_shell shell;
    t_command *cmds;

    // setup signal
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    signal(SIGQUIT, SIG_IGN);

    shell.env = envp;
    shell.exit_status = 0;
    shell.heredoc_fd = -1;
    shell.pid = 0;
    shell.path = NULL;

    while (1)
    {
        char *prompt = readline("minishell$ ");
        input = prompt;
        if (!input)
            break;

        if (input[0] == '\0')
        {
            free(input);
            continue;
        }

        add_history(input);
        cmds = parse_input(input, &shell);

        if (!cmds)
        {
            free(input);
            continue;
        }

        print_command(cmds); // test
        // TODO: execute commands here

        free(input);
        // TODO: free_commands(cmds)
    }

    return 0;
}
