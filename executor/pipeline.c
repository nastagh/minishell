/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 12:19:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/22 20:50:22 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

char	*ft_find_in_path(char *cmd, char **envp)
{
	char	*path_env;
	char	**paths;
	char	*full;
	int		i;

	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	path_env = ft_getenv("PATH", envp, 4);
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	free(path_env);
	i = -1;
	while (paths[++i])
	{
		full = ft_strjoin_three(paths[i], "/", cmd);
		if (access(full, X_OK) == 0)
		{
			ft_free_matrix(&paths);
			return (full);
		}
		free(full);
	}
	ft_free_matrix(&paths);
	return (NULL);
}

// paths example "ls", "./myprogram", "/usr/bin/ls"

static void	ft_exec_cmd(t_cmd *cmd, char **envp)
{
	char	*path;

	path = ft_find_in_path(cmd->args[0], envp);
	if (!path)
	{
		ft_putstr_fd("minishell: command not found: ", 2);
		ft_putendl_fd(cmd->args[0], 2);
		ft_free_matrix(&envp);
		ft_free_matrix(&cmd->args);
		ft_free_matrix(&cmd->in_redirs);
		ft_free_matrix(&cmd->out_redirs);
		exit(127);
	}
	execve(path, cmd->args, envp);
	perror(cmd->args[0]);
	free(path);
	exit(126);
}

static void	ft_child_process(t_cmd *cmd, char ***envp, t_pipex *p, int i)
{
	int	in_fd;
	int	out_fd;
	int	*p_in;
	int	*p_out;

	p_in = NULL;
	p_out = NULL;
	if (i > 0)
		p_in = &p->pipes[i - 1][0];
	if (i < p->n_cmds - 1)
		p_out = &p->pipes[i][1];
	ft_setup_signals_child();
	if (ft_apply_redirs(cmd, &in_fd, &out_fd) < 0)
		exit(g_status);
	ft_setup_input_output(p_in, in_fd, p_out, out_fd);
	ft_close_all_pipes(p);
	if (ft_is_builtin(cmd->args[0]))
		exit(ft_exec_builtin(cmd->args, envp));
	ft_exec_cmd(cmd, *envp);
}

static int	ft_fork_cmd(t_pipex *p, int i, t_cmd *cmd, char ***envp)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
		return (perror("fork"), -1);
	if (pid == 0)
		ft_child_process(cmd, envp, p, i);
	else
		p->pids[i] = pid;
	return (0);
}

// p->pipes[0] = [ read_end_0 , write_end_0 ]
// p->pipes[1] = [ read_end_1 , write_end_1 ]

// Command 0 (first)
// stdin = terminal (no p_in)
// stdout → write end of pipe 0 → p->pipes[0][1]
// p_in = NULL;                   // no input from previous command
// p_out = &p->pipes[0][1];       // write end of pipe 0
// dup2(*p_out, STDOUT_FILENO);   // stdout → pipe write end

// Command 1 (middle)
// stdin ← read end of pipe 0 → p->pipes[0][0]
// stdout → write end of pipe 1 → p->pipes[1][1]
// p_in = &p->pipes[0][0];        // read end of pipe 0
// p_out = &p->pipes[1][1];       // write end of pipe 1
// dup2(*p_in, STDIN_FILENO);     // stdin ← pipe read end

// Command 2 (last)
// stdin ← read end of pipe 1 → p->pipes[1][0]
// stdout = terminal (no p_out)

int	ft_execute_pipeline(t_list *cmds, char ***envp)
{
	t_pipex	p;
	t_list	*node;
	int		i;

	ft_init_pipes(&p, ft_lstsize(cmds));
	node = cmds;
	i = 0;
	while (node)
	{
		if (ft_fork_cmd(&p, i, node->content, envp) < 0 || g_status == 130)
			break ;
		if (i > 0)
		{
			close(p.pipes[i - 1][0]);
			close(p.pipes[i - 1][1]);
		}
		node = node->next;
		i++;
	}
	ft_close_all_pipes(&p);
	ft_setup_signals_parent_exec();
	ft_wait_all(p.pids, p.n_cmds);
	ft_free_pipes(&p);
	return (g_status);
}

// cat file.txt | grep "foo" | wc -l

// Pipe 0: connects cat’s stdout(fd 1) → grep’s stdin (fd 0)
// Pipe 1: connects grep’s stdout(fd 1) → wc’s stdin (fd 0)

// p.n_cmds = 3
// p.n_pipes = 2

// p.pipes[0] → [ p[0][0], p[0][1] ]  // Pipe 0: cat → grep
// p.pipes[1] → [ p[1][0], p[1][1] ]  // Pipe 1: grep → wc

// p.pids[0] → PID of cat
// p.pids[1] → PID of grep
// p.pids[2] → PID of wc

// Child 0 (cat):
// dup2(p.pipes[0][1], STDOUT_FILENO) → stdout → Pipe 0 write end.
// Close all unused fds.

// Child 1 (grep):
// dup2(p.pipes[0][0], STDIN_FILENO) → stdin ← Pipe 0 read end.
// dup2(p.pipes[1][1], STDOUT_FILENO) → stdout → Pipe 1 write end.
// Close all unused fds.

// Child 2 (wc):
// dup2(p.pipes[1][0], STDIN_FILENO) → stdin ← Pipe 1 read end.
// Close all unused fds.