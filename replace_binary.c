/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   replace_binary.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjungk <minjungk@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/05 00:03:50 by minjungk          #+#    #+#             */
/*   Updated: 2024/06/22 23:48:56 by minjungk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libexternal.h"

static char	**getpath(char **envp)
{
	int	i;

	i = 0;
	while (envp && envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (ft_split(envp[i] + 5, ':'));
		++i;
	}
	return (NULL);
}

static int	_try(char *dir, char **cmd)
{
	int		found;
	char	*tmp[2];

	tmp[0] = ft_strjoin(dir, "/");
	tmp[1] = ft_strjoin(tmp[0], *cmd);
	found = (tmp[1] && access(tmp[1], F_OK | X_OK) == 0);
	if (found)
	{
		free(*cmd);
		*cmd = tmp[1];
	}
	else
		free(tmp[1]);
	free(tmp[0]);
	return (found);
}

void	replace_binary(char **envp, char **cmd)
{
	int		i;
	int		found;
	char	**path;

	if (envp == NULL || cmd == NULL)
		return ;
	path = getpath(envp);
	i = 0;
	found = 0;
	while (path && path[i])
	{
		if (found == 0)
			found = _try(path[i], cmd);
		free(path[i]);
		++i;
	}
	free(path);
}
