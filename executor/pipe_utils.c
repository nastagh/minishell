/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 12:19:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/29 18:23:30 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

void	ft_init_pipes(t_pipex *p, int n_cmds)
{
	int	i;

	p->n_cmds = n_cmds;
	p->n_pipes = n_cmds - 1;
	if (p->n_pipes > 0)
		p->pipes = malloc((sizeof(int *) * p->n_pipes));
	else
		p->pipes = NULL;
	p->pids = malloc((sizeof(pid_t)) * n_cmds);
	i = 0;
	while (i < p->n_pipes)
	{
		p->pipes[i] = malloc(sizeof(int) * 2);
		pipe(p->pipes[i]);
		i++;
	}
}

void	ft_close_all_pipes(t_pipex *p)
{
	int	i;

	i = 0;
	while (i < p->n_pipes)
	{
		close(p->pipes[i][0]);
		close(p->pipes[i][1]);
		i++;
	}
}
// p->pipes[0][0] = 3 (read end)fd
// p->pipes[0][1] = 4 (write end)fd

// dup2(4, STDOUT_FILENO);  // now fd 1 points to the pipe’s write end
// close(3);                // not needed here
// close(4);                // original fd closed, but fd 1 still valid
// dup2(3, STDIN_FILENO); // now stdin is pipe read end
// close(3);
// close the *original* fd 3 (we still have stdin pointing to it)
// close(4);              // cmd1 doesn’t need write end at all

void	ft_free_pipes(t_pipex *p)
{
	int	i;

	i = 0;
	while (i < p->n_pipes)
	{
		free(p->pipes[i]);
		i++;
	}
	free(p->pipes);
	free(p->pids);
}

void	ft_wait_all(pid_t *pids, int n_cmds)
{
	int	i;
	int	status;

	i = 0;
	while (i < n_cmds)
	{
		if (waitpid(pids[i], &status, 0) > 0)
		{
			if (i == n_cmds - 1)
			{
				if (WIFEXITED(status))
					g_status = WEXITSTATUS(status);
				else if (WIFSIGNALED(status))
					g_status = 128 + WTERMSIG(status);
			}
		}
		i++;
	}
}

void	ft_setup_input_output(int *p_in, int in_fd, int *p_out, int out_fd)
{
	if (in_fd >= 0)
	{
		dup2(in_fd, STDIN_FILENO);
		close(in_fd);
	}
	else if (p_in)
	{
		dup2(*p_in, STDIN_FILENO);
		close(*p_in);
	}
	if (out_fd >= 0)
	{
		dup2(out_fd, STDOUT_FILENO);
		close(out_fd);
	}
	else if (p_out)
	{
		dup2(*p_out, STDOUT_FILENO);
		close(*p_out);
	}
}
