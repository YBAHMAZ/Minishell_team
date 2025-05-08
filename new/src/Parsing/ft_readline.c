//!	Don't forget to remove this before finishing project__________________________________________

#include "../../minishell.h"

char	*ft_readline(const char *prompt)
{
	static char	buffer[1024];
	size_t		len;

	printf("%s", prompt);
	if (fgets(buffer, sizeof(buffer), stdin))
	{
		len = ft_strlen(buffer);
		if (len > 0 && buffer[len - 1] == '\n')
			buffer[len - 1] = '\0';
		return (buffer);
	}
	return (NULL);
}
//!__________________________________________________________________________________________________