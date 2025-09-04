## Check and describe the behavior of unclosed quotes, backslashes or semicolons

- Unclosed qoutes: an unclosed quote will result in an error or cause the shell to wait for the user to complete the input. As we can see if we write ``echo "hello`` and press enter without closing the quotes ". The shell will wait for the closing quote, giving us a different prompt.

- Backslashes: this ``\`` is used to escape characters, allowing you to enter special characters, like ``\n``.

- Semicolons: this ``;`` allow multiple commands to be run sequentially. If there's an unclosed semicolon, the shell should properly handle the input and expect further commands.
