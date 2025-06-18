


// typedef struct s_node {
//     void *ptr;
//     struct s_node *next;
// } t_node;

// static t_node *head = NULL;


// void gc_add(void *ptr) {
//     t_node *new = malloc(sizeof(t_node));
//     if (!new)
//     return;
//     new->ptr = ptr;
//     new->next = head;
//     head = new;
// }
// void *gc_malloc(size_t size) {
//     void *ptr = malloc(size);
//     if (!ptr)
//         return NULL;
//     gc_add(ptr);
//     return ptr;
// }

// void gc_free_all(void) {
//     t_node *tmp;
//     while (head) {
//         tmp = head;
//         head = head->next;
//         free(tmp->ptr);
//         free(tmp);
//     }
// }


// int main() {
//     char *input = readline("minishell > ");
//     if (input)
//         gc_add(input); // register the input
//     printf("Input: %s\n", input);

//     gc_free_all(); // free everything
//     return 0;
// }
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct s_env {
    char *key;
    char *value;
    struct s_env *next;
    struct s_env *prev;
} t_env;

typedef struct s_shell {
    t_env *env;
    int exit_status;
    int heredoc_fd;
    char **path;
} t_shell;

char *get_key(char *str) {
    int i = 0;
    while (str[i] && str[i] != '=')
        i++;
    char *new_str = (char *)malloc(sizeof(char) * (i + 1));
    if (!new_str) return NULL;
    i = 0;
    while (str[i] && str[i] != '=') {
        new_str[i] = str[i];
        i++;
    }
    new_str[i] = '\0';
    return new_str;
}

char *get_value(char *str) {
    int i = 0;
    while (str[i] && str[i] != '=')
        i++;
    if (!str[i])
        return strdup("");
    i++;
    int len = strlen(str + i);
    char *new_str = malloc(len + 1);
    if (!new_str)
        return NULL;
    strcpy(new_str, str + i);
    return new_str;
}

t_env *creat_node(char *key, char *value) {
    t_env *node = malloc(sizeof(t_env));
    if (!node)
        return NULL;
    node->key = key;
    node->value = value;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

void append_node(t_env **head, char *key, char *value) {
    t_env *new = creat_node(key, value);
    if (!new) return;
    
    if (!*head) {
        *head = new;
        return;
    }
    
    t_env *tmp = *head;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = new;
    new->prev = tmp;
}

void init_shell(t_shell *shell, char **envp) {
    shell->env = NULL;
    int i = 0;
    while (envp[i]) {
        char *key = get_key(envp[i]);
        char *value = get_value(envp[i]);
        if (key && value) {
            append_node(&shell->env, key, value);
        } else {
            free(key);
            free(value);
        }
        i++;
    }
    shell->exit_status = 0;
}

int main(int argc, char **argv, char **envp) {
    t_shell shell;
    init_shell(&shell, envp);
    printf(" -> %d\n", shell.exit_status);
    while (shell.env)
    {
        printf("{\n\tkey : %s\n\tvalue : %s\n}\n", shell.env->key, shell.env->value);
        shell.env = shell.env->next;
    }

    // TODO: Add code to free all allocated memory
    
    return 0;
}