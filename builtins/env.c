/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/11 08:35:42 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	ft_env(char **args, char **env)
{
	int	i;

	if (args[1])
	{
		printf("env: No options or arguments allowed\n");
		return (1);
	}
	i = 0;
	while (env[i])
	{
		printf("%s\n", env[i]);
		i++;
	}
	return (0);
}

// char *args_env[]={"env",NULL};
// char *args_env[]={"env","test",NULL};

// char *fake_env[] = {
// 		"PATH=/usr/bin:/bin",
// 		"HOME=/home/testuser",
// 		"USER=tester",
// 		NULL
// 	};