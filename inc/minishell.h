/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aortigos <aortigos@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 14:45:45 by amikhail          #+#    #+#             */
/*   Updated: 2025/08/30 11:37:52 by aortigos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../libft/libft.h"
# include "colors.h"
# include "get_next_line.h"
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/ioctl.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

# define READ_END 0
# define WRITE_END 1

typedef struct s_prompt
{
	t_list	*cmds;
	char	**envp;
}			t_prompt;

typedef struct s_cmd
{
	char	**args;
	char	**in_redirs;
	char	**out_redirs;
}			t_cmd;

typedef struct s_pipex
{
	int		**pipes;
	pid_t	*pids;
	int		n_cmds;
	int		n_pipes;
}			t_pipex;

extern int	g_status;

// builtins
int			ft_echo(char **args);
int			ft_cd(char **args, char ***envp);
int			ft_pwd(void);
int			ft_env(char **args, char **env);
int			ft_exit(char **args);
int			ft_export(char **args, char ***env);
int			ft_unset(char **args, char ***env);

// builtin
int			ft_is_builtin(char *cmd);
int			ft_exec_builtin(char **token, char ***env);

// executor
int			ft_execute(t_list *cmds, char ***env);
int			ft_apply_redirs(t_cmd *cmd, int *in_fd, int *out_fd);
void		ft_init_pipes(t_pipex *p, int n_cmds);
void		ft_close_all_pipes(t_pipex *p);
void		ft_free_pipes(t_pipex *p);
void		ft_wait_all(pid_t *pids, int n_cmds);
void		ft_setup_input_output(int *p_in, int in_fd, int *p_out, int out_fd);
int			ft_open_infile(char *file);
int			ft_open_outfile(char *file, int append);
char		*ft_find_in_path(char *cmd, char **envp);

// builtins
int			ft_echo(char **args);

// parcer

char		**ft_tokenizer(char *str);
char		**ft_expand_tokens(char **tokens, char **envp);
char		*ft_get_var_value(char *name, char **envp);
t_list		*ft_parse_tokens(char **tokens);
int			ft_execute_pipeline(t_list *cmds, char ***envp);

// signals

void		ft_setup_signals_prompt(void);
void		ft_setup_signals_heredoc(void);
void		ft_setup_signals_child(void);
void		ft_sigint_prompt(int sig);
void		ft_setup_signals_parent_exec(void);

// Utils

void		ft_free_matrix(char ***str);
int			ft_matrixlen(char **str);
char		**ft_dup_matrix(char **str);
char		**ft_matrix_replace_in(char ***big, char **small, int n);
char		**ft_extend_matrix(char **in, char *newstr);
int			is_valid_identifier(char *str);
int			is_quote(char c);
int			is_space(char c);
int			is_special(char c);
int			ft_strchr_i(const char *s, int c);
char		*ft_strjoin_free_both(char *s1, char *s2);
char		*ft_strjoin_char(char *res, char c);
char		*ft_strjoin_free_first(char *res, const char *s2);
char		*ft_strjoin_three(char *s1, char *s2, char *s3);
void		ft_free_cmds(t_list *cmds);
void		ft_free_tokens(char **tokens);
void		ft_sort_env(char **env);
void		ft_handle_exit(char **tokens, t_prompt *prompt);
void		handle_tokens_null(char *out);
int			is_cmds_valid(t_list *cmds, char **envp);
void		handle_invalid_cmd(t_prompt *prompt, char *out);

// Env
char		*ft_getenv(char *var, char **envp, int n);
char		**ft_setenv(char *var, char *value, char **envp, int n);

// Prompt

char		*ft_getprompt(t_prompt prompt);
t_prompt	init_vars(t_prompt prompt, char *str, char **argv);

// Custom Cmd

void		exec_custom(char ***out, char *full, char *args, char **envp);

void		ft_free_tokens(char **tokens);
void		ft_cleanup(t_prompt *prompt);

#endif