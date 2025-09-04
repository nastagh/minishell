### Briefly explain the following functions: echo -n, cd, pwd, export, unset, env

### echo with option -n

Print text to the standard output without a trailing newline. This is useful when you want to print something on the same line as the next command's output.

```bash
echo -n "Hello, World!"
```

### cd with relative or abs. path

Change the current directory to the specified path. If a relative path is provided, it changes to that directory relative to the current working directory. If an absolute path is provided, it changes to that directory regardless of the current working directory.

```bash
cd /path/to/directory  # Absolute path
cd relative/path/to/directory  # Relative path
```

### pwd with no options

Print the current working directory. This command outputs the full path of the directory you are currently in.

```bash
pwd
```

### export with no options

Set environment variables or mark them for export to child processes. If used without options, it lists all exported variables in the current shell session.

```bash
export
```

### unset with no options

Remove a variable or function from the environment. If used without options, it does not perform any action but can be used to unset specific variables by providing their names.

```bash
unset VARIABLE_NAME  # Unset a specific variable
```

### env with no options or arguments

Print the current environment variables. This command displays all the environment variables that are currently set in the shell session.

```bash
env
```

### exit with no options

Exit the current shell session. If used without options, it exits with the exit status of the last command executed. You can also specify an exit status.

```bash
exit 0  # Exit with status 0 (success)
exit 1  # Exit with status 1 (failure)
```