/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 14:45:20 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/29 16:28:15 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "inc/minishell.h"

static t_prompt	ft_init_prompt(char **argv, char **envp)
{
	t_prompt	prompt;
	char		*str;

	str = NULL;
	prompt.cmds = NULL;
	prompt.envp = ft_dup_matrix(envp);
	g_status = 0;
	prompt = init_vars(prompt, str, argv);
	return (prompt);
}

char	**ft_tokenize_and_expand(char *out, char **envp)
{
	char	**tokens;
	char	**expanded;

	tokens = ft_tokenizer(out);
	if (!tokens)
		return (NULL);
	expanded = ft_expand_tokens(tokens, envp);
	ft_free_tokens(tokens);
	return (expanded);
}

static void	ft_process_input(char *out, t_prompt *prompt)
{
	char	**tokens;

	if (!out || !*out)
		return ;
	tokens = ft_tokenize_and_expand(out, prompt->envp);
	if (!tokens)
		return (handle_tokens_null(out));
	if (tokens[0] && ft_strncmp(tokens[0], "exit", 5) == 0)
	{
		ft_handle_exit(tokens, prompt);
		return ;
	}
	g_status = 0;
	prompt->cmds = ft_parse_tokens(tokens);
	ft_free_tokens(tokens);
	if (!prompt->cmds || !is_cmds_valid(prompt->cmds, prompt->envp))
	{
		handle_invalid_cmd(prompt, out);
		return ;
	}
	ft_execute(prompt->cmds, &prompt->envp);
	ft_free_cmds(prompt->cmds);
	prompt->cmds = NULL;
	add_history(out);
}

static void	ft_loop(t_prompt *prompt)
{
	char	*str;
	char	*out;

	while (1)
	{
		ft_setup_signals_prompt();
		str = ft_getprompt(*prompt);
		if (!str)
			str = ft_strdup("guest@minishell $ ");
		out = readline(str);
		free(str);
		if (!out)
			break ;
		ft_process_input(out, prompt);
		free(out);
	}
	ft_cleanup(prompt);
}

int	main(int argc, char **argv, char **envp)
{
	t_prompt	prompt;

	(void)argc;
	prompt = ft_init_prompt(argv, envp);
	ft_loop(&prompt);
	return (0);
}

// readline.supp
// {
//     readline
//     Memcheck:Leak
//     match-leak-kinds: reachable
//     ...
//     fun:readline
// }
// valgrind --suppressions=readline.supp --leak-check=full --show-leak-kinds=all
//  ./minishell