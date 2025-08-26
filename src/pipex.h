/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 12:58:55 by pprejith          #+#    #+#             */
/*   Updated: 2025/08/26 20:43:00 by pprejith         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <unistd.h>
# include <sys/wait.h>

# include "../includes/libft/libft.h"

void	handle_error(char *error_msg, int exit_code);
char	*find_cmd_path(char *cmd);
char	*get_env(char *name, char **envp);
void	exec_pipex(int fd_in, int fd_out, char **argv, char **envp);

#endif