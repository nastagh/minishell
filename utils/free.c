/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 19:11:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/28 13:58:28 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

void	ft_free_cmds(t_list *cmds)
{
	t_list	*tmp;
	t_cmd	*cmd;

	while (cmds)
	{
		tmp = cmds->next;
		cmd = (t_cmd *)cmds->content;
		ft_free_tokens(cmd->args);
		ft_free_tokens(cmd->in_redirs);
		ft_free_tokens(cmd->out_redirs);
		free(cmd);
		free(cmds);
		cmds = tmp;
	}
}

void	ft_free_tokens(char **tokens)
{
	int	i;

	i = 0;
	if (!tokens)
		return ;
	while (tokens[i])
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
}

void	ft_cleanup(t_prompt *prompt)
{
	if (prompt->envp)
		ft_free_matrix(&prompt->envp);
	if (prompt->cmds)
		ft_free_cmds(prompt->cmds);
	rl_clear_history();
}
