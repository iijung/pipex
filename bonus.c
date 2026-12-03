/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: minjungk <minjungk@student.42seoul.>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/02 19:28:30 by minjungk          #+#    #+#             */
/*   Updated: 2023/05/05 03:43:40 by minjungk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

extern int	heredoc(char *word);

static t_pipex	*_new(int argc, char **argv, char **envp, char *word)
{
	if (word == NULL && argc >= 5)
		return (new_pipex(argc - 3, argv + 2, envp));
	if (word != NULL && argc >= 6)
		return (new_pipex(argc - 4, argv + 3, envp));
	return (NULL);
}

int	main(int argc, char **argv, char **envp)
{
	int				ret;
	char			*heredoc_word;
	t_pipex			*pipex;
	struct s_pipex	*content;

	heredoc_word = NULL;
	if (argc > 2 && ft_strncmp(argv[1], "here_doc", 9) == 0)
		heredoc_word = argv[2];
	pipex = _new(argc, argv, envp, heredoc_word);
	if (pipex == NULL)
		return (EXIT_FAILURE);
	content = pipex->content;
	content->in_fd = heredoc(heredoc_word);
	if (heredoc_word == NULL)
		content->infile = argv[1];
	content = ft_lstlast(pipex)->content;
	content->outfile = argv[argc - 1];
	content->outflag = O_CREAT | O_TRUNC | O_WRONLY;
	if (heredoc_word)
		content->outflag = O_CREAT | O_APPEND | O_WRONLY;
	ret = run_pipex(pipex);
	ft_lstclear(&pipex, free_pipex);
	return (ret);
}
