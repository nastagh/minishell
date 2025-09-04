/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/06/24 20:54:48 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static int	is_numeric(char *str)
{
	if (!str || !*str)
		return (0);
	if (*str == '-' || *str == '+')
		str++;
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}

int	ft_exit(char **args)
{
	int	code;

	printf("exit\n");
	if (args[1] && !is_numeric(args[1]))
	{
		printf("exit: numeric argument required\n");
		return (255);
	}
	if (args[1] && args[2])
	{
		printf("exit: too many arguments\n");
		return (-1);
	}
	if (args[1])
		code = ft_atoi(args[1]) % 256;
	else
		code = 0;
	return (code);
}

void	ft_handle_exit(char **tokens, t_prompt *prompt)
{
	int	code;

	code = ft_exit(tokens);
	if (code == -1)
	{
		ft_free_tokens(tokens);
		g_status = 1;
		return ;
	}
	ft_free_tokens(tokens);
	ft_cleanup(prompt);
	exit(code);
}

// char *args_exit[]={"exit", NULL};
// char *args_exit[]={"exit","test", NULL};
// char *args_exit[]={"exit","test","skjd",NULL};
// char *args_exit[]={"exit","202",NULL};
// char *args_exit[]={"exit","202","test",NULL};

// exit            -> print exit, exit(0)
// exit test       -> print exit,print error, exit(255)
// exit test cvbd  -> print error, exit(255)
// exit 202        -> print exit, exit(202)
// exit 202 201 jb  -> print exit,print error
