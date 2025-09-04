## The shell has a **working history**

### How can we resolve this?

For this task, we are going to use **add_history()**, which is included in the [History  library](https://tiswww.case.edu/php/chet/readline/history.html), and accessible through the Readline library (**<readline/history.h>**).

This function allows us to add an input to a history.

### About the function

```c
void add_history(const char *string)
```

`add_history` places **`string`** at the end of the history list. The associated data field (if any) is set to NULL. If the maximum number of history entries has been set using stifle_history(), and the new number of history entries would exceed that maximum, the oldest history entry is removed.

#### Warnings!

> Don´t forget to use **-lreadline** param while compiling

---

### Ideas on how to apply it

On every input, we can use ``add_history(input)`` to add it to the history
