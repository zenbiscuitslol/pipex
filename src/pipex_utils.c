/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pprejith <pprejith@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 12:56:43 by pprejith          #+#    #+#             */
/*   Updated: 2025/10/04 13:07:11 by pprejith         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*get_env(char *name, char **envp)
{
	int	i;
	int	len;

	len = ft_strlen(name);
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(name, envp[i], len) == 0 && envp[i][len] == '=')
			return (envp[i] + len + 1);
		i++;
	}
	return (NULL);
}

char	*validate_cmd_path(char *cmd)
{
	int	fd;

	fd = open(cmd, O_RDONLY);
	if (fd >= 0)
	{
		close(fd);
		return (ft_strdup(cmd));
	}
	return (NULL);
}

int	check_file_exists(char *path)
{
	int	fd;
	int	result;

	fd = open(path, O_RDONLY);
	result = (fd >= 0);
	if (result)
		close(fd);
	return (result);
}

static char	*find_cmd_dir(char **dirs, char *cmd)
{
	int		i;
	char	*temp;
	char	*full_path;

	i = -1;
	while (dirs[++i])
	{
		temp = ft_strjoin(dirs[i], "/");
		full_path = ft_strjoin(temp, cmd);
		free(temp);
		if (check_file_exists(full_path))
			return (free_array(dirs), full_path);
		free(full_path);
	}
	free_array(dirs);
	return (NULL);
}

char	*find_cmd_exec(char *cmd, char **envp)
{
	char	*path;
	char	**dirs;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (validate_cmd_path(cmd));
	path = get_env("PATH", envp);
	if (!path)
		return (NULL);
	dirs = ft_split(path, ':');
	if (!dirs)
		return (NULL);
	return (find_cmd_dir(dirs, cmd));
}
