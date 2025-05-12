#include "../../minishell.h"

char *ft_readline(const char *prompt) {
    static char buffer[1024];
    printf("%s", prompt);
    if (fgets(buffer, sizeof(buffer), stdin)) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
        return buffer;
    }
    return NULL;
}
