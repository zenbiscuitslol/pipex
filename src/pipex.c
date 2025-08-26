/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 12:56:39 by pprejith          #+#    #+#             */
/*   Updated: 2025/08/26 20:35:41 by pprejith         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	int	fd_in;
	int	fd_out;

	if (argc != 5)
		handle_error("Format ./pipex <infile> <cmd1> <cmd2> <outfile>", 1);

	fd_in = open(argv[1], O_RDONLY);
	if(fd_in < 0)
		handle_error("Error: Can't find infile", 1);
	fd_out = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if(fd_out < 0)
		handle_error("Error: Can't create outfile", 1);
	close(fd_in);
	close(fd_out);

	exec_pipex(fd_in, fd_out, argv, envp);
	return (0);
}
