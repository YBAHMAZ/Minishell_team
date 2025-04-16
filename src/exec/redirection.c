/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhairi <hkhairi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 20:14:34 by hkhairi           #+#    #+#             */
/*   Updated: 2025/04/11 20:16:17 by hkhairi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./executor.h"

void redirect_output(char *filename, int append) {
    int fd;
    
    if (append) {
        fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);  // >> operator
    } else {
        fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);   // > operator
    }

    if (fd == -1) {
        perror("Failed to open file");
        return;
    }

    if (dup2(fd, STDOUT_FILENO) == -1) {
        perror("Failed to redirect output");
        close(fd);
        return;
    }

    close(fd);
}