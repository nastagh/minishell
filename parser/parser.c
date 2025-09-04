/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amikhail <amikhail@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:19:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/10 17:04:50 by amikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void	ft_add_redirection(t_cmd *cmd, char *op, char *file, int out)
{
	if (out)
	{
		cmd->out_redirs = ft_extend_matrix(cmd->out_redirs, op);
		cmd->out_redirs = ft_extend_matrix(cmd->out_redirs, file);
	}
	else
	{
		cmd->in_redirs = ft_extend_matrix(cmd->in_redirs, op);
		cmd->in_redirs = ft_extend_matrix(cmd->in_redirs, file);
	}
}

static void	parse_token_group(char **tokens, int *i, t_cmd *cmd)
{
	char	*op;
	char	*file;

	if (!ft_strncmp(tokens[*i], "<", 2) || !ft_strncmp(tokens[*i], "<<", 3))
	{
		op = tokens[(*i)++];
		file = tokens[(*i)++];
		ft_add_redirection(cmd, op, file, 0);
	}
	else if (!ft_strncmp(tokens[*i], ">", 2) || !ft_strncmp(tokens[*i], ">>",
			3))
	{
		op = tokens[(*i)++];
		file = tokens[(*i)++];
		ft_add_redirection(cmd, op, file, 1);
	}
	else
		cmd->args = ft_extend_matrix(cmd->args, tokens[(*i)++]);
}

static t_list	*new_cmd_node(void)
{
	t_cmd	*cmd;
	t_list	*node;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->in_redirs = NULL;
	cmd->out_redirs = NULL;
	node = ft_lstnew(cmd);
	if (!node)
	{
		free(cmd);
		return (NULL);
	}
	return (node);
}

static int	ft_handle_pipe(t_list **cmds, t_list **node, t_cmd **cmd)
{
	*node = new_cmd_node();
	if (!*node)
		return (1);
	ft_lstadd_back(cmds, *node);
	*cmd = (*node)->content;
	return (0);
}

t_list	*ft_parse_tokens(char **tokens)
{
	t_list	*cmds;
	t_list	*node;
	t_cmd	*cmd;
	int		i;

	cmds = NULL;
	node = new_cmd_node();
	if (!node)
		return (NULL);
	ft_lstadd_back(&cmds, node);
	cmd = node->content;
	i = 0;
	while (tokens[i])
	{
		if (ft_strncmp(tokens[i], "|", 2) == 0)
		{
			if (ft_handle_pipe(&cmds, &node, &cmd))
				return (cmds);
			i++;
		}
		else
			parse_token_group(tokens, &i, cmd);
	}
	return (cmds);
}

// cat <in.txt | grep hello <<EOF >out.txt

// t_list cmds
// ├── content → t_cmd[0]: {
//                  args=[ "cat" , NULL],
//                  in_redirs=["<","in.txt" ,NULL],
//                  out_redirs=NULL}
// └── next
//       ├── content → t_cmd[1]: {
//                     args=["grep", "hello", NULL],
//                     in_redirs=["<<","EOF",NULL],
//                     out_redirs=[">", "out.txt",NULL]}
//       └── next → NULL
