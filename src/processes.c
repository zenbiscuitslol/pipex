/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 12:56:46 by pprejith          #+#    #+#             */
/*   Updated: 2025/08/26 19:29:46 by pprejith         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"


void	child_process(int input_fd, int output_fd, char *cmd, char **envp)
{
	char	**args;
	char	*cmd_path;

	dup_2(input_fd, STDIN_FILENO);
	dup_2(output_fd, STDOUT_FILENO);
	close(input_fd);
	close(output_fd);
	args = ft_split(cmd, ' ');
	cmd_path = find_cmd_path(args[0]);
	if (!cmd_path || execve(cmd_path, args, envp) == -1)
	{
		handle_error("Error executing command", 127);
		exit(127);
	}
}
