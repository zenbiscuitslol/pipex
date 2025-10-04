/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 12:56:46 by pprejith          #+#    #+#             */
/*   Updated: 2025/10/04 13:09:42 by pprejith         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	child_process(int input_fd, int output_fd, char *cmd, char **envp)
{
	char	**args;
	char	*cmd_path;

	if (!cmd || !*cmd)
		(write(2, "Error: Empty command\n", 21), exit(127));
	if (dup2(input_fd, STDIN_FILENO) == -1
		|| dup2(output_fd, STDOUT_FILENO) == -1)
		exit(1);
	close(input_fd);
	close(output_fd);
	args = ft_split(cmd, ' ');
	if (!args)
		exit(1);
	cmd_path = find_cmd_path(args[0], envp);
	if (!cmd_path)
	{
		write(2, "Command not found: ", 19);
		write(2, args[0], ft_strlen(args[0]));
		write(2, "\n", 1);
		free_array(args);
		exit(127);
	}
	execve(cmd_path, args, envp);
	(perror("Error executing command"), free(cmd_path), free_array(args),
		exit(126));
}

static void	start_child_process(int fd_in, int pipe_out, char *cmd, char **envp)
{
	if (fd_in < 0)
	{
		fd_in = open("/dev/null", O_RDONLY);
		if (fd_in < 0)
			handle_error("infile", 1);
	}
	child_process(fd_in, pipe_out, cmd, envp);
}

void	exec_pipex(int fd_in, int fd_out, char **argv, char **envp)
{
	int		p[2];
	pid_t	pids[2];
	int		st;

	if (pipe(p) == -1)
		handle_error("pipe", 1);
	pids[0] = fork();
	if (pids[0] == -1)
		handle_error("fork", 1);
	if (pids[0] == 0 && (close(p[0]) || 1))
		start_child_process(fd_in, p[1], argv[2], envp);
	pids[1] = fork();
	if (pids[1] == -1)
		handle_error("fork", 1);
	if (pids[1] == 0 && (close(p[1]) || 1))
		child_process(p[0], fd_out, argv[3], envp);
	close(p[0]);
	close(p[1]);
	if (fd_in >= 0)
		close(fd_in);
	if (fd_out >= 0)
		close(fd_out);
	waitpid(pids[0], NULL, 0);
	waitpid(pids[1], &st, 0);
	exit(st / 256);
}
