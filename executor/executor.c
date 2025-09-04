/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/06/24 20:46:34 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static int	ft_is_single_builtin(t_list *cmds)
{
	t_cmd	*cmd;

	if (ft_lstsize(cmds) != 1)
		return (0);
	cmd = cmds->content;
	if (!cmd || !cmd->args || !cmd->args[0])
		return (0);
	return (ft_is_builtin(cmd->args[0]));
}

static void	ft_dup_redirs(int in_fd, int out_fd)
{
	if (in_fd >= 0)
	{
		dup2(in_fd, STDIN_FILENO);
		close(in_fd);
	}
	if (out_fd >= 0)
	{
		dup2(out_fd, STDOUT_FILENO);
		close(out_fd);
	}
}

static void	ft_restore_stdio(int s_in, int s_out)
{
	dup2(s_in, STDIN_FILENO);
	dup2(s_out, STDOUT_FILENO);
	close(s_in);
	close(s_out);
}

static void	ft_run_single_builtin(t_cmd *cmd, char ***envp)
{
	int	in_fd;
	int	out_fd;
	int	s_in;
	int	s_out;

	if (ft_apply_redirs(cmd, &in_fd, &out_fd) < 0)
		return ;
	s_in = dup(STDIN_FILENO);
	s_out = dup(STDOUT_FILENO);
	ft_dup_redirs(in_fd, out_fd);
	g_status = ft_exec_builtin(cmd->args, envp);
	ft_restore_stdio(s_in, s_out);
}

int	ft_execute(t_list *cmds, char ***envp)
{
	if (!cmds)
		return (0);
	if (ft_is_single_builtin(cmds))
	{
		if (ft_apply_redirs(cmds->content, &(int){-1}, &(int){-1}) < 0)
			return (g_status);
		ft_run_single_builtin(cmds->content, envp);
		return (g_status);
	}
	return (ft_execute_pipeline(cmds, envp));
}

// 1. If no commands → return
// Nothing to run.

// 2. Count commands in list
// n = ft_lstsize(cmds)

// 3. If only one command and it’s a builtin
// Apply redirections.
// Save stdin/stdout (dup()).
// Redirect (dup2()) if needed.
// Run builtin in parent process (exec_builtin).
// Restore stdin/stdout.
// Update g_status.

// 4. Else (external or pipeline)
// Create n-1 pipes.
// For each command i in list:
// fork().
// Child:
// Reset signals to default.
// Apply redirections.
// Connect stdin/stdout to correct pipe ends (dup2()).
// Close all unused fds.
// If builtin → run & exit(status).
// Else → execve().
// Parent:
// Close pipe ends not needed.
// Store child PID.

// 5. After launching all
// Parent closes all pipes.
// Wait for all children (waitpid).
// Set g_status to last child’s exit code.

// SOME TEST
// •	echo hello
// •	echo hello > out → ls -> cat out -> out file contains “hello”.
// •	ls | wc -l
// •	cat <<EOF | wc -l → heredoc
// •	cd /nonexistent
