/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjungk <minjungk@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 00:00:00 by minjungk          #+#    #+#             */
/*   Updated: 2026/12/04 00:00:00 by minjungk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

extern void	replace_binary(char **envp, char **cmd);

static void	_die(char *name, int status)
{
	perror(name);
	exit(status);
}

static void	_redirect_in(struct s_pipex *content)
{
	if (content->in_fd == -1 && content->infile)
	{
		content->in_fd = open(content->infile, O_RDONLY);
		if (content->in_fd == -1)
			_die(content->infile, EXIT_FAILURE);
	}
	if (content->in_fd == -1)
		return ;
	if (dup2(content->in_fd, STDIN_FILENO) == -1)
		_die("dup2", EXIT_FAILURE);
	close(content->in_fd);
	content->in_fd = -1;
}

static void	_redirect_out(struct s_pipex *content)
{
	if (content->outfile)
	{
		if (content->out_fd != -1)
			close(content->out_fd);
		content->out_fd = open(content->outfile, content->outflag, 0644);
		if (content->out_fd == -1)
			_die(content->outfile, EXIT_FAILURE);
	}
	if (content->out_fd == -1)
		return ;
	if (dup2(content->out_fd, STDOUT_FILENO) == -1)
		_die("dup2", EXIT_FAILURE);
	close(content->out_fd);
	content->out_fd = -1;
}

void	exec_child(struct s_pipex *content)
{
	_redirect_in(content);
	_redirect_out(content);
	if (content->argv == NULL || content->argv[0] == NULL)
	{
		ft_putendl_fd("pipex: command not found", STDERR_FILENO);
		exit(127);
	}
	if (access(content->argv[0], F_OK | X_OK) == -1)
		replace_binary(content->envp, content->argv);
	execve(content->argv[0], content->argv, content->envp);
	_die(content->argv[0], 127);
}
