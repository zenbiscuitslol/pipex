/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 12:56:46 by pprejith          #+#    #+#             */
/*   Updated: 2025/08/29 22:46:49 by pprejith         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	child_process(int input_fd, int output_fd, char *cmd, char **envp)
{
	char	**args;
	char	*cmd_path;

	dup2(input_fd, STDIN_FILENO);
	dup2(output_fd, STDOUT_FILENO);
	args = ft_split(cmd, ' ');
	if (!args || !args[0])
	{
		handle_error("Error: Empty command", 127);
		exit(127);
	}
	cmd_path = find_cmd_path(args[0], envp);
	if (!cmd_path)
		(free_array(args), handle_error("Command not found", 127), exit(127));
	if (execve(cmd_path, args, envp) == -1)
	{
		free(cmd_path);
		free_array(args);
		handle_error("Error executing command", 127);
		exit(127);
	}
	close(input_fd);
	close(output_fd);
}

void	exec_pipex(int fd_in, int fd_out, char **argv, char **envp)
{
	int		pipe_fds[2];
	pid_t	pid1;
	pid_t	pid2;

	if (pipe(pipe_fds) == -1)
		handle_error("Pipe not created", 1);
	pid1 = fork();
	if (pid1 < 0)
		handle_error("Couldn't fork", 1);
	else if (pid1 == 0)
		(close(pipe_fds[0]), child_process(fd_in, pipe_fds[1], argv[2], envp));
	pid2 = fork();
	if (pid2 < 0)
		handle_error("Couldn't fork", 1);
	else if (pid2 == 0)
		(close(pipe_fds[1]), child_process(pipe_fds[0], fd_out, argv[3], envp));
	close(fd_in);
	close(fd_out);
	close(pipe_fds[0]);
	close(pipe_fds[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
}
