/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amikhail <amikhail@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 21:53:49 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/15 21:53:49 by amikhail         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int			g_status;

void	ft_sigint_prompt(int sig)
{
	(void)sig;
	g_status = 130;
	write(1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	ft_setup_signals_prompt(void)
{
	signal(SIGINT, ft_sigint_prompt);
	signal(SIGQUIT, SIG_IGN);
}

void	ft_setup_signals_child(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

static void	ft_sigint_heredoc(int sig)
{
	(void)sig;
	close(STDIN_FILENO);
	exit(130);
}

void	ft_setup_signals_heredoc(void)
{
	signal(SIGINT, ft_sigint_heredoc);
	signal(SIGQUIT, SIG_IGN);
}

//      g_status = 130;              // mark Ctrl-C
// 		write(1, "\n", 1);           // newline
// 		rl_replace_line("", 0);       // clear current input
// 		rl_on_new_line();             // move cursor to new line
// 		rl_redisplay();               // redraw prompt

// SIG_DFL Ctrl+C kills child
// SIG_DFL Ctrl+\ shows core dump

// TESTS
// run minishell
// precc Ctrl-C
// echo $? -> 130

// cat << EOF
// hello
// press Ctrl-c
// echo $?   -> 130

// sleep 10
// Ctrl-c
// echo $?  -> 130

// yes | head -n 1000000
// Ctrl-c
