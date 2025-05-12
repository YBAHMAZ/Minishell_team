// #include <unistd.h>  // لـ chdir
// #include <stdio.h>   // لـ perror
// #include <stdlib.h>  // لـ exit
// #include <string.h>  // لـ strlen

// int	main(int argc, char **argv)
// {
// 	if (argc != 2)
// 	{
// 		write(2, "Usage: ./cd <directory>\n", 25);
// 		return (1);
// 	}

// 	if (chdir(argv[1]) != 0)
// 	{
// 		perror("cd");
// 		return (1);
// 	}

// 	char path[1024];
// 	if (getcwd(path, sizeof(path)) != NULL)
// 	{
// 		write(1, "Now in: ", 9);
// 		write(1, path, strlen(path));
// 		write(1, "\n", 1);
// 	}
// 	else
// 	{
// 		perror("getcwd");
// 	}

// 	return (0);
// }


#include <unistd.h>    // chdir, getcwd
#include <stdio.h>     // perror
#include <stdlib.h>    // exit
#include <string.h>    // strlen
#include <readline/readline.h>
#include <readline/history.h>

int	main(void)
{
	char *input;
	char path[1024];

	while (1)
	{
		input = readline("cd> ");
		if (!input)
			break;

		if (strncmp(input, "exit", 4) == 0)
		{
			free(input);
			break;
		}

		if (chdir(input) != 0)
		{
			perror("cd");
		}
		else
		{
			if (getcwd(path, sizeof(path)) != NULL)
			{
				write(1, "Now in: ", 9);
				write(1, path, strlen(path));
				write(1, "\n", 1);
			}
			else
			{
				perror("getcwd");
			}
		}

		free(input);
	}

	return (0);
}
