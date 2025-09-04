/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/06/24 20:39:32 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	ft_is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	return (ft_strncmp(cmd, "echo", 5) == 0 || ft_strncmp(cmd, "cd", 3) == 0
		|| ft_strncmp(cmd, "pwd", 4) == 0 || ft_strncmp(cmd, "env", 4) == 0
		|| ft_strncmp(cmd, "exit", 5) == 0 || ft_strncmp(cmd, "export", 7) == 0
		|| ft_strncmp(cmd, "unset", 6) == 0);
}

// Checks if a command is one of the 7 required built-ins

int	ft_exec_builtin(char **token, char ***env)
{
	if (ft_strncmp(token[0], "echo", 5) == 0)
		return (ft_echo(token));
	if (ft_strncmp(token[0], "cd", 3) == 0)
		return (ft_cd(token, env));
	if (ft_strncmp(token[0], "pwd", 4) == 0)
		return (ft_pwd());
	if (ft_strncmp(token[0], "env", 4) == 0)
		return (ft_env(token, *env));
	if (ft_strncmp(token[0], "exit", 5) == 0)
		ft_exit(token);
	if (ft_strncmp(token[0], "export", 7) == 0)
		return (ft_export(token, env));
	if (ft_strncmp(token[0], "unset", 6) == 0)
		return (ft_unset(token, env));
	return (1);
}
