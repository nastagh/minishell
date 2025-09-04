/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amikhail <amikhail@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 12:19:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/12 17:04:50 by amikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void	ft_heredoc_child(int write_fd, char *delim)
{
	char	*line;
	char	*buffer;

	ft_setup_signals_heredoc();
	buffer = ft_calloc(1, 1);
	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (!ft_strncmp(line, delim, ft_strlen(delim) + 1))
		{
			free(line);
			break ;
		}
		buffer = ft_strjoin_free_both(buffer, ft_strjoin(line, "\n"));
		free(line);
	}
	write(write_fd, buffer, ft_strlen(buffer));
	free(buffer);
	close(write_fd);
	exit(0);
}

static int	ft_heredoc(char *delim)
{
	int		p[2];
	pid_t	pid;
	int		status;

	if (pipe(p) < 0)
		return (-1);
	pid = fork();
	if (pid == 0)
	{
		close(p[0]);
		ft_heredoc_child(p[1], delim);
	}
	close(p[1]);
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	ft_setup_signals_prompt();
	if (WIFEXITED(status))
		g_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		g_status = 128 + WTERMSIG(status);
	if (g_status != 130)
		return (p[0]);
	close(p[0]);
	return (-1);
}

static int	ft_handle_in_redirs(t_cmd *cmd, int *in_fd)
{
	int	i;

	i = 0;
	while (cmd->in_redirs && cmd->in_redirs[i])
	{
		if (!ft_strncmp(cmd->in_redirs[i], "<", 2))
		{
			*in_fd = ft_open_infile(cmd->in_redirs[i + 1]);
			if (*in_fd < 0)
			{
				g_status = 1;
				return (-1);
			}
		}
		else if (!ft_strncmp(cmd->in_redirs[i], "<<", 3))
		{
			*in_fd = ft_heredoc(cmd->in_redirs[i + 1]);
			if (*in_fd < 0)
				return (-1);
		}
		i += 2;
	}
	return (0);
}

static void	ft_handle_out_redirs(t_cmd *cmd, int *out_fd)
{
	int	i;

	i = 0;
	while (cmd->out_redirs && cmd->out_redirs[i])
	{
		if (!ft_strncmp(cmd->out_redirs[i], ">", 2))
			*out_fd = ft_open_outfile(cmd->out_redirs[i + 1], 0);
		else if (!ft_strncmp(cmd->out_redirs[i], ">>", 3))
			*out_fd = ft_open_outfile(cmd->out_redirs[i + 1], 1);
		i += 2;
	}
}

int	ft_apply_redirs(t_cmd *cmd, int *in_fd, int *out_fd)
{
	*in_fd = -1;
	*out_fd = -1;
	if (ft_handle_in_redirs(cmd, in_fd) < 0)
		return (-1);
	ft_handle_out_redirs(cmd, out_fd);
	return (0);
}
