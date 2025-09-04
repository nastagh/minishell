/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amikhail <amikhail@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 14:27:19 by amikhail          #+#    #+#             */
/*   Updated: 2025/06/14 14:14:44 by amikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

static size_t	get_count_of_words(const char *s, char c)
{
	size_t	i;
	int		in_word;

	i = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			i++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (i);
}

// static char	*get_word(char *trimed_s, char c)
// {
// 	char	*sub;
// 	char	*last_occ;

// 	last_occ = ft_strrchr(trimed_s, c);
// 	if (last_occ == NULL)
// 		sub = trimed_s;
// 	else
// 		sub = ft_strtrim(last_occ, &c);
// 	return (sub);
// }

// static void	spliting(int j, char *trimed_s, char **word_array, char c)
// {
// 	char	*sub;

// 	while (j >= 0)
// 	{
// 		sub = get_word(trimed_s, c);
// 		if (*sub)
// 			word_array[j--] = ft_strdup(sub);
// 		ft_bzero(trimed_s + ft_strlen(trimed_s) - ft_strlen(sub) - 1, 1);
// 		free(sub);
// 	}
// }

char	**ft_split(const char *s, char c)
{
	char	**out;
	size_t	i;
	size_t	len;
	size_t	count;

	count = get_count_of_words(s, c);
	out = ft_calloc(count + 1, sizeof(char *));
	if (!out)
		return (NULL);
	i = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
		{
			len = 0;
			while (s[len] && s[len] != c)
				len++;
			out[i++] = ft_substr(s, 0, len);
			s += len;
		}
	}
	out[i] = NULL;
	return (out);
}

// Allocates (with malloc(3)) and returns an array
// of strings obtained by splitting ’s’ using the
// character ’c’ as a delimiter. The array must end
// with a NULL pointer.

// 1. count parts of word between "c" == word_array elements
// 2. if we dont'd have occurances => s
// 3. look for occurances and return pointer of the last
// (going at the end of word)
// 4. then trimed value of pointer that returns and push to array
// 5. replace subs in main string as 0 ("cutting")