## The shell displays a **prompt** when waiting for a new command.

### How can we resolve this?

For this task, we are going to use **`readline()`**, which is included in the [Readline  library](https://tiswww.case.edu/php/chet/readline/rltop.html) (**<readline/readline.h>**). Check [the information on external functions](3-external_functions.md#readline) for more details on the `readline` function.

What comes next is a brief description of the function, some warnings and some ideas on how to apply it for this task.

The `readline()` function allows us to write a prompt and wait for an input.


### About the function

```c
char * readline(const char *prompt)
```

`readline()` will read a line from the terminal and return it, using **`prompt`** as a prompt. The line returned is allocated with `malloc()`, so it should be freed with `free()` when no longer needed. The line returned has the final newline removed, so only the text of the line remains.

#### Warnings!

> Dont forget to use **-lreadline** param while compiling

###

> Dont forget to free it when ending the program

---

### Ideas on how to apply it

We should make an infinite loop for showing us that prompt after every input, until we send any ending signal to the programm.

```c
while (1)
{
    char *input = readline("minishell> ");
	// If input is NULL, it means EOF (Ctrl+D), so we exit the loop
    if (!input) {
        printf("exit\n");
        break;
    }

    // Process input...
    free(input); // Important: readline uses malloc so we need to free the memory
	// to avoid memory leaks
}

```
