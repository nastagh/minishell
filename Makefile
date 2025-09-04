NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror
LDFLAGS = -lreadline $(LIBFT)

LIBFT_PATH = ./libft
LIBFT = $(LIBFT_PATH)/libft.a

SRCS = main.c \
		builtins/echo.c builtins/cd.c builtins/pwd.c builtins/env.c \
		builtins/exit.c builtins/export.c builtins/unset.c \
		executor/executor.c executor/builtin.c executor/redir_utils.c\
		executor/redir.c executor/pipeline.c executor/pipe_utils.c\
		utils/utils.c utils/prompt.c utils/matrix.c utils/env.c \
		utils/custom_cmd.c utils/join.c utils/free.c utils/validation.c\
		parser/tokenizer.c parser/expander.c parser/expander_utils.c parser/parser.c\
		gnl/get_next_line.c gnl/get_next_line_utils.c \
		signals/signals.c signals/signals_utils.c \

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make bonus -C $(LIBFT_PATH)

clean:
	rm -f $(OBJS)
	make -C $(LIBFT_PATH) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_PATH) fclean

re: fclean all

.PHONY: all clean fclean re
