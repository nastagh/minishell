/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/11 08:32:24 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static char	*ft_get_quoted_part(char *str, int *i)
{
	char	quote;
	int		start;
	char	*part;

	quote = str[(*i)];
	start = (*i)++;
	while (str[*i] && str[*i] != quote)
		(*i)++;
	if (!str[*i])
	{
		printf("minishell: syntax error: unclosed quote\n");
		return (NULL);
	}
	(*i)++;
	part = ft_substr(str, start, *i - start);
	return (part);
}

static char	*ft_get_word_part(char *str, int *i)
{
	int	start;

	start = *i;
	while (str[*i] && !is_space(str[*i]) && !is_quote(str[*i])
		&& !is_special(str[*i]))
		(*i)++;
	return (ft_substr(str, start, *i - start));
}

static char	*ft_get_word_token(char *str, int *i)
{
	char	*buf;
	char	*part;

	buf = ft_calloc(1, 1);
	while (str[*i] && !is_space(str[*i]) && !is_special(str[*i]))
	{
		if (is_quote(str[*i]))
			part = ft_get_quoted_part(str, i);
		else
			part = ft_get_word_part(str, i);
		if (!part)
		{
			free(buf);
			return (NULL);
		}
		buf = ft_strjoin_free_both(buf, part);
	}
	return (buf);
}

static char	*ft_get_special_token(char *str, int *i)
{
	int	start;

	start = *i;
	if ((str[*i] == '<' || str[*i] == '>') && str[*i + 1] == str[*i])
	{
		(*i) += 2;
		return (ft_substr(str, start, 2));
	}
	else if (str[*i] == '|')
	{
		(*i)++;
		return (ft_strdup("|"));
	}
	else
	{
		(*i)++;
		return (ft_substr(str, start, 1));
	}
}

char	**ft_tokenizer(char *str)
{
	char	**tokens;
	char	*token;
	int		i;

	tokens = NULL;
	i = 0;
	while (str[i])
	{
		while (str[i] && is_space(str[i]))
			i++;
		if (!str[i])
			break ;
		if (is_special(str[i]))
			token = ft_get_special_token(str, &i);
		else
			token = ft_get_word_token(str, &i);
		if (!token)
		{
			ft_free_tokens(tokens);
			return (NULL);
		}
		tokens = ft_extend_matrix(tokens, token);
		free(token);
	}
	return (tokens);
}
