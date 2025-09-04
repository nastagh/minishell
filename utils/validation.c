/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amikhail <amikhail@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:19:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/10 17:04:50 by amikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static int	is_only_spaces(char *out)
{
	char	*trimmed;
	int		result;

	trimmed = ft_strtrim(out, " \t\n");
	if (!trimmed)
		return (1);
	result = (*trimmed == '\0');
	free(trimmed);
	return (result);
}

static int	ft_valid_cmd(char *cmd, char **envp)
{
	char	*full_path;

	if (!cmd || !*cmd)
		return (0);
	if (ft_is_builtin(cmd))
		return (1);
	full_path = ft_find_in_path(cmd, envp);
	if (full_path)
	{
		free(full_path);
		return (1);
	}
	return (0);
}

void	handle_tokens_null(char *out)
{
	if (is_only_spaces(out))
		g_status = 0;
	else
	{
		g_status = 2;
		add_history(out);
	}
}

void	handle_invalid_cmd(t_prompt *prompt, char *out)
{
	ft_putstr_fd("minishell: command not found: ", 2);
	if (prompt->cmds && prompt->cmds->content)
		ft_putendl_fd(((t_cmd *)prompt->cmds->content)->args[0], 2);
	g_status = 127;
	ft_free_cmds(prompt->cmds);
	prompt->cmds = NULL;
	add_history(out);
}

int	is_cmds_valid(t_list *cmds, char **envp)
{
	if (!cmds || !cmds->content)
		return (0);
	return (ft_valid_cmd(((t_cmd *)cmds->content)->args[0], envp));
}
