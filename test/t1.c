#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

void task_1()
{
    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    int newfd = dup(fd);
    write(fd, "hello\n", strlen("hello\n"));
    write(newfd, "hello\n", strlen("hello\n"));
    close(newfd);
}

void task_2()
{
    int fd = open("log.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    dup2(fd , STDOUT_FILENO);
    printf("hello\n");
    close(fd);
}

void task_3()
{
    int fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    int save_stdout = dup(STDOUT_FILENO);
    dup2(fd , STDOUT_FILENO);
    printf("Hello");
    dup2(save_stdout, STDOUT_FILENO);
}

int main()
{

    task_3();

    return 0;
}

