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

int	ft_cd(char **args, char ***envp)
{
	char	*oldpwd;
	char	*pwd;
	char	*path;

	oldpwd = getcwd(NULL, 0);
	if (args[1] && args[2])
		return (free(oldpwd), printf("cd: too many arguments\n"), 1);
	if (!args[1])
	{
		path = ft_get_var_value("HOME", *envp);
		if (!path)
			return (free(oldpwd), printf("cd: HOME not set\n"), 1);
	}
	else
		path = args[1];
	if (chdir(path) != 0)
		return (perror("cd"), free(oldpwd), 1);
	pwd = getcwd(NULL, 0);
	if (oldpwd)
		*envp = ft_setenv("OLDPWD", oldpwd, *envp, 6);
	if (pwd)
		*envp = ft_setenv("PWD", pwd, *envp, 3);
	free(oldpwd);
	free(pwd);
	return (0);
}

// cd            -> cd $HOME
// cd (no HOME)  -> error
// cd <dir>      -> cd <dir>

// char *args[]={"cd", NULL};
// char *args[]={"cd", "/tmp"};
