/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amikhail <amikhail@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 21:53:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/18 21:53:49 by amikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void	ft_sigint_parent_exec(int sig)
{
	(void)sig;
	g_status = 130;
	write(1, "\n", 1);
}

void	ft_setup_signals_parent_exec(void)
{
	signal(SIGINT, ft_sigint_parent_exec);
	signal(SIGQUIT, SIG_IGN);
}
