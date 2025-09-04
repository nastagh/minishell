/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/11 08:36:38 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void	ft_append_dollar(char *token, int *i, char **res, char **envp)
{
	char	*value;
	int		start;
	char	*name;

	if (token[*i + 1] == '?')
	{
		value = ft_itoa(g_status);
		*res = ft_strjoin_free_both(*res, value);
		(*i) += 2;
		return ;
	}
	start = ++(*i);
	while (token[*i] && (ft_isalnum(token[*i]) || token[*i] == '_'))
		(*i)++;
	if (*i == start)
	{
		*res = ft_strjoin_char(*res, '$');
		return ;
	}
	name = ft_substr(token, start, *i - start);
	value = ft_get_var_value(name, envp);
	free(name);
	if (value)
		*res = ft_strjoin_free_first(*res, value);
}

static void	ft_handle_double_quote(char *token, int *i, char **res, char **envp)
{
	(*i)++;
	while (token[*i] != '"' && token[*i])
	{
		if (token[*i] == '$')
			ft_append_dollar(token, i, res, envp);
		else
		{
			*res = ft_strjoin_char(*res, token[*i]);
			(*i)++;
		}
	}
	if (token[*i] == '"')
		(*i)++;
}

static void	ft_skip_single_quote(char *token, int *i, char **res)
{
	int	start;

	start = ++(*i);
	while (token[*i] != '\'' && token[*i])
		(*i)++;
	*res = ft_strjoin_free_both(*res, ft_substr(token, start, *i - start));
	if (token[*i] == '\'')
		(*i)++;
}

static char	*ft_expand_var(char *token, char **envp)
{
	char	*res;
	int		i;

	res = ft_calloc(1, 1);
	i = 0;
	while (token[i])
	{
		if (token[i] == '\'')
			ft_skip_single_quote(token, &i, &res);
		else if (token[i] == '"')
			ft_handle_double_quote(token, &i, &res, envp);
		else if (token[i] == '$')
			ft_append_dollar(token, &i, &res, envp);
		else
		{
			res = ft_strjoin_char(res, token[i]);
			i++;
		}
	}
	return (res);
}

char	**ft_expand_tokens(char **tokens, char **envp)
{
	int		i;
	char	**expanded;

	if (!tokens)
		return (NULL);
	expanded = (char **)malloc((ft_matrixlen(tokens) + 1) * sizeof(char *));
	if (!expanded)
		return (NULL);
	i = 0;
	while (tokens[i])
	{
		expanded[i] = ft_expand_var(tokens[i], envp);
		i++;
	}
	expanded[i] = NULL;
	return (expanded);
}
// Expand $VAR into its value from envp
// Expand $? into the last exit code
// Do not expand inside 'single quotes'
// Expand inside "double quotes"
// Leave tokens unchanged if they contain no $

// Tests
// export USER=minishell
// echo Hello $USER
// echo $?
// echo '$USER'   -> Expected: $USER
// echo "$USER"   -> Expected: minishell
// echo "User: $USER, Home: $HOME"
// echo $NOT_DEFINED     -> Expected: (empty line)
// echo '$USER is user' "$USER is user"
// 			-> Expected: $USER is user minishell is user
// echo "$USER$HOME"