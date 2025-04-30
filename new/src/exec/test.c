/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 19:51:19 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/13 14:15:29 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./executor.h"

void execute_command(t_command *commands, t_global *glob, char **envp)
{
    (void)glob;
    t_command *current = commands;
    int pipefd[2];
    int prev_fd = -1;
    
    while (current)
    {
        // إذا كان هناك pipe بين الأوامر، نقوم بإنشاء pipe جديد
        if (current->next)
            pipe(pipefd);

        pid_t pid = fork();  // إنشاء عملية جديدة

        if (pid == 0)  // في العملية الفرعية
        {
            if (current->outfile)
            {
                int fd = open(current->outfile, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (fd < 0)
                {
                    perror("open");
                    exit(1);
                }
                dup2(fd, STDOUT_FILENO);
                close(fd);
            }
            // إعادة توجيه المدخلات إذا كانت موجودة
            if (prev_fd != -1)
            {
                dup2(prev_fd, STDIN_FILENO);
                close(prev_fd);
            }

            // إعادة توجيه المخرجات إذا كان هناك pipe
            if (current->next)
            {
                close(pipefd[0]);  // إغلاق القناة المدخلة في هذه العملية
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);
            }

            // تنفيذ الأمر باستخدام execve
            printf("Executing: %s\n", current->content[0]);
            execve(current->content[0], current->content, envp);
            perror("execve failed");
            exit(1);  // إذا فشل التنفيذ
        }
        
        // إغلاق الـ pipe في العملية الأصلية
        if (prev_fd != -1)
            close(prev_fd);

        if (current->next)
        {
            close(pipefd[1]);
            prev_fd = pipefd[0];
        }

        current = current->next;
    }

    // انتظار جميع العمليات الفرعية
    while (wait(NULL) > 0);
}
