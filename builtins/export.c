/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amikhail <amikhail@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 15:37:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/06/14 17:04:50 by amikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void	print_export(char **env)
{
	char	**copy;
	int		i;
	char	*eq;

	copy = ft_dup_matrix(env);
	ft_sort_env(env);
	i = 0;
	while (copy[i])
	{
		eq = (ft_strchr(env[i], '='));
		if (eq)
		{
			*eq = '\0';
			printf("declare -x %s=\"%s\"\n", env[i], eq + 1);
			*eq = '=';
		}
		else
			printf("declare -x %s\n", copy[i]);
		i++;
	}
	ft_free_matrix(&copy);
}

static int	find_env_index(char *arg, char **env)
{
	char	*eq;
	int		i;
	int		len;

	eq = ft_strchr(arg, '=');
	if (!eq)
		return (-1);
	len = eq - arg;
	i = 0;
	while (env[i])
	{
		if ((ft_strncmp(env[i], arg, len) == 0) && arg[len] == '=')
			return (i);
		i++;
	}
	return (-1);
}

static int	count_env(char **env)
{
	int	i;

	i = 0;
	while (env[i])
		i++;
	return (i);
}

static int	add_or_update_env(char *arg, char ***env)
{
	int		i;
	char	**new_env;

	i = find_env_index(arg, *env);
	if (i >= 0)
	{
		free((*env)[i]);
		(*env)[i] = ft_strdup(arg);
		return (0);
	}
	i = count_env(*env);
	new_env = (char **)malloc((i + 2) * sizeof(char *));
	if (!new_env)
		return (1);
	i = 0;
	while ((*env)[i])
	{
		new_env[i] = (*env)[i];
		i++;
	}
	new_env[i++] = ft_strdup(arg);
	new_env[i] = NULL;
	free(*env);
	*env = new_env;
	return (0);
}

int	ft_export(char **args, char ***env)
{
	int	i;

	i = 1;
	if (!args[1])
	{
		print_export(*env);
		return (0);
	}
	while (args[i])
	{
		if (args[i][0] == '-' && args[i][1])
		{
			printf("export: options not allowed\n");
			return (1);
		}
		if (!is_valid_identifier(args[i]))
		{
			printf("export: not a valid identifier\n");
			return (1);
		}
		else
			add_or_update_env(args[i], env);
		i++;
	}
	return (0);
}

// char *args_export[]={"export",NULL};
// check valid_identifier
//      "VAR"      -> valid
//      "VAR1"      -> valid
//      "_VAR"      -> valid
//      "VAR=123"      -> valid
//      "1VAR"      -> invalid
//      "VAR-TEST"      -> invalid
//      "=TEST"      -> invalid

// minishell> export TEST=hello
// minishell> export

// minishell> env
// minishell> export TEST=world
// minishell> env | grep TEST
// TEST=world

// minishell> export 1BAD=value
// export: not a valid identifier

// minishell> export -x
// export: options not allowed

// minishell> export FOO=bar BAR=baz
// minishell> env | grep FOO
// FOO=bar
// minishell> env | grep BAR
// BAR=baz