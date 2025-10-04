/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 12:56:39 by pprejith          #+#    #+#             */
/*   Updated: 2025/10/04 12:54:12 by pprejith         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	handle_error(char *error_msg, int exit_code)
{
	perror(error_msg);
	exit(exit_code);
}

void	free_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

int	main(int argc, char **argv, char **envp)
{
	int	fd_in;
	int	fd_out;

	if (argc != 5)
	{
		write(2, "Usage: ./pipex <infile> <cmd1> <cmd2> <outfile>\n", 48);
		exit(1);
	}
	if (!argv[2] || !*argv[2] || !argv[3] || !*argv[3])
	{
		write(2, "Error: No command\n", 18);
		exit(1);
	}
	fd_in = open(argv[1], O_RDONLY);
	if (fd_in < 0)
		write(2, "Error: Invalid infile\n", 22);
	fd_out = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	exec_pipex(fd_in, fd_out, argv, envp);
	if (fd_in >= 0)
		close(fd_in);
	if (fd_out >= 0)
		close(fd_out);
	return (0);
}

// ./pipex infile "ls -l" "wc -l" outfile
// ./pipex infile "wc -l" "ls -l" outfile
// ./pipex infile "grep -i hello" "sort -r" outfile
// ./pipex infile "ls -la /tmp" "head -5" outfile
// ./pipex nonexistent_file "cat" "wc" outfile
// ./pipex infile "invalid_cmd" "wc -l" outfile
// ./pipex infile "ls -l" "invalid_cmd" outfile
// ./pipex infile "invalid1" "invalid2" outfile
// ./pipex infile "" "wc -l" outfile
// ./pipex infile "true" "wc -l" outfile
// ./pipex large_file.txt "grep pattern" "wc -w" outfile
// ./pipex infile "yes | head -1000" "wc -l" outfile
// ./pipex infile "/bin/ls" "/usr/bin/wc" outfile