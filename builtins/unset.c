/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/06/24 20:49:49 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void	remove_var(char *arg, char ***env)
{
	int	i;
	int	len;

	len = ft_strlen(arg);
	i = 0;
	while ((*env)[i])
	{
		if (ft_strncmp((*env)[i], arg, len) == 0 && (*env)[i][len] == '=')
		{
			free((*env)[i]);
			while ((*env)[i + 1])
			{
				(*env)[i] = (*env)[i + 1];
				i++;
			}
			(*env)[i] = NULL;
			return ;
		}
		i++;
	}
}

int	ft_unset(char **args, char ***env)
{
	int	i;

	i = 1;
	while (args[i])
	{
		if (args[i][0] == '-' && args[i][1])
		{
			printf("unset: options not allowed\n");
			return (1);
		}
		if (!is_valid_identifier(args[i]))
		{
			printf("unset: not a valid identifier\n");
			return (1);
		}
		else
			remove_var(args[i], env);
		i++;
	}
	return (0);
}
