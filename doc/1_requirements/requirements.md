
--- 

## Use cases
1. The shell displays a **prompt** when waiting for a new command.
2. The shell has a **working history**.
3. Search and launch the right executable (based on the PATH variable or using a relative or an absolute path).
4. Use at most **one global variable to indicate a received signal**. Consider the implications: this approach ensures that your signal handler will not access your main data structures.

	***Be careful. This global variable must only store the signal number and must not provide any additional information or access to data. Therefore, using "norm" type structures in the global scope is forbidden.***

5. The shell must not interpret **unclosed quotes**, **backslashes** or **semicolons**.
6. Handle ' and " to make the shell not to interpret the metacharacters in a quoted sequence (with " there is an exception which is the character `$`).
7. Implement `>, <` from bash.
8. Implement `<<` to receive a delimiter, and read input until finding this delimiter. **This doesn´t have to update the history**!!!!!!
9. Implement `>>` to redirect the output in append mode.
10. Implement pipes (`|`).
11. Implement working with environment variables (`$` followed by a `$`).
12. Implement `$?`.
13. Implement `CTRL-C, CTRL-D, CTRL-\` like in bash.
14. Implement:
	- `echo` with option `-n`.
	- `cd` with only a relative or abs. path.
	- `pwd` with no options!!
	- `export` with no options!!
	- `unset` with no options!!
	- `env` with **no options or arguments**!!
	- `exit` with no options!!

---