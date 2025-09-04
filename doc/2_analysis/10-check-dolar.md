## Check what ``$?`` does

When a command is executed in the shell, it returns an exit status

The value ``$?`` gives you that status right after a command finishes

### What can we do with this in minishell?

Our minishell has to track the exit status of the last command executed.
Then, when the user types ``$?`` the shell should output that value

### How can we get the output value?

Its stored into the var ``WEXITSTATUS(status)``
