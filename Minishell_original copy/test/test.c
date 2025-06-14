#include <unistd.h>
#include <stdio.h>

int main() {
    char *args[] = {"/usr/bin/ls", "a", NULL};  // argv: command + argument + NULL
    char *envp[] = {NULL};  // environment variables (can pass NULL or inherit)

    if (execve("/usr/bin/ls", args , envp) == -1) {
        // perror("execve failed");
    }

    return 1;  // execve only returns on failure
}
