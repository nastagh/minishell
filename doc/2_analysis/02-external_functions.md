# Checking allowed external functions

## Overview

In this file, you will find a short explanation for each of the external functions that 42 allows for the minishell project:

> readline, rl_clear_history, rl_on_new_line, rl_replace_line, rl_redisplay, add_history, printf, malloc, free, write, access, open, read, close, fork, wait, waitpid, wait3, wait4, signal, sigaction, sigemptyset, sigaddset, kill, exit, getcwd, chdir, stat, lstat, fstat, unlink, execve, dup, dup2, pipe, opendir, readdir, closedir, strerror, perror, isatty, ttyname, ttyslot, ioctl, getenv, tcseattr, tcgetattr, tgent, tgetflag, tgetnum, tgetstr, tgoto, tputs

It turns out that many of these funcitnos are actually functions that customize the behavior of the readline function. Thus, the information on these functions (namely, `rl_clear_history`, `rl_on_new_line`, `rl_replace_line`, `rl_redisplay`, `add_history`) is included in the section on readline.


---
## <a name="readline"></a>`readline`

This function allows us to wait for an user input, while showing a prompt. See [[1-prompt]] for information on using this to display a prompt in the terminal. See [Readline  library](https://tiswww.case.edu/php/chet/readline/rltop.html) for the official documentation.


### About the function

#### Signature
```c
char *readline(const char *prompt)
```

`readline()` will read a line from the terminal and return it, using **`prompt`** as a prompt. The line returned is allocated with `malloc()`, so it should be freed with `free()` when no longer needed. The line returned has the final newline removed, so only the text of the line remains.

#### How to use it

The following has been taken from the [Readline library documentation](https://web.mit.edu/gnu/doc/html/rlman_2.html) from the MIT website.


Many programs provide a command line interface, such as mail, ftp, and sh. For such programs, the default behaviour of Readline is sufficient. This section describes how to use Readline in the simplest way possible, perhaps to replace calls in your code to `gets()` or `fgets()`.

The function `readline()` prints a prompt and then reads and returns a single line of text from the user. The line readline returns is allocated with `malloc()`; you should `free()` the line when you are done with it. The declaration for readline in ANSI C is


```c
char *readline (char *prompt);
```

So, one might say

```c
char *line = readline ("Enter a line: ");
```

in order to read a line of text from the user. The line returned has the final newline removed, so only the text remains.

If readline encounters an `EOF` while reading the line, and the line is empty at that point, then `(char *)NULL` is returned. Otherwise, the line is ended just as if a newline had been typed.

If you want the user to be able to get at the line later, (with `C-p` for example), you must call [`add_history()`](#add_history) ***to save the line away in a history list*** of such lines.


```c
add_history (line);
```

For full details on the GNU History Library, [see the associated manual](https://tiswww.case.edu/php/chet/readline/history.html).

#### Custom functions for readline

Readline provides many functions for manipulating the text of the line. In [the MIT documentation site](https://web.mit.edu/gnu/doc/html/rlman_2.html#SEC23) we can find a description of the various functions and variables defined within the Readline library which allow a user program to add customized functionality to Readline. Here, we just describe the allowed functions for the project:


##### <a name="rl_clear_history"></a>`rl_clear_history`


Since there's the possibility of having a history for `readline`, we can also do things with this history. The `rl_clear_history` function clears the history list by deleting all of the entries, in the same manner as the [History library’s](https://tiswww.case.edu/php/chet/readline/history.html) `clear_history()` function. This differs from `clear_history` because it frees private data Readline saves in the history list.

###### Signature
```c
void rl_clear_history()
```


##### <a name="rl_on_new_line"></a>`rl_on_new_line`

The `readline` function assumes that it is the only one writing on the terminal. If you are using `printf` or `write` to write a new line of text to the terminal, you must call `rl_on_new_line()` before calling `readline()`. This function tells the readline library that you have moved onto a new line, and it should update its internal state accordingly.

It is used to update the line buffer and the cursor position. We use it when we want to move the cursor to a new line without actually adding a new line to the input. Not using it can cause the cursor to be in the wrong position when we call `readline()`.

###### Signature

```c
void rl_on_new_line();
```


##### <a name="rl_replace_line"></a>`rl_replace_line`

This function is used to replace the current content in the command line with a new string. It is used to update the current line in the readline buffer without adding a new line.
The `clear_undo` parameter is used to specify whether to clear the undo buffer or not. If `clear_undo` is set to 1, the *undo* buffer will be cleared, and the user will not be able to undo the changes made by this function.

The *undo* buffer is a feature of the readline library that allows the user to undo changes made to the current line, usually by pressing `Ctrl + _` (underscore). When the user makes changes to the line, the readline library saves the previous state of the line in the *undo* buffer. If the user presses `Ctrl + _`, the readline library restores the line to its previous state. If `clear_undo` is set to 0, the *undo* buffer will not be cleared, and the user will be able to undo the changes made by this function.

###### Signature

```c
void rl_replace_line(const char *string, int clear_undo)
```


##### <a name="rl_redisplay"></a>`rl_redisplay`

Changes what's displayed on the screen to reflect the current contents of rl_line_buffer. It doesn't return any value.

Its used after having done any change in the prompt, like when using `rl_replace_line()`. Without calling this function, the changes made over the prompt won't be displayed on the screen.

###### Signature

```c
void rl_redisplay()
```



##### <a name="add_history"></a>`add_history`

This function is used to add a new line to the history. Places `string` at the end of the history list. The associated data field (if any) is set to `NULL`. If the maximum number of history entries has been set using `stifle_history()`, and the new number of history entries would exceed that maximum, the oldest history entry is removed.

```c
void add_history(const char *string)
```

---

## `printf`, `malloc`, `free`, `write`

Functions like `printf`, `malloc`, `free` and `write` won't be explained here, as they should be known at this point.

### Warnings!

> Don't forget to include the `stdio.h` header file when using `printf`.
> Don't forget to include the `stdlib.h` header file when using `malloc` and `free`.
> Also, don't forget to include the `unistd.h` header file when using `write`.

---

## <a name="wait"></a>`wait`

Included in `sys/wait.h`. This function is used to wait for state changes in a child process.

This function waits for state changes in a child process of the calling process (see the [`fork`](#fork) section below). It suspends execution of the calling process until one of its children terminates. The terminated child process is removed from the system and its resources are reclaimed. On success, the process ID of the terminated child is returned. If there are no children, -1 is returned.

A state change is considered to be: the child terminated; the child was stopped by a signal; or the child was resumed by a signal. If a wait is not performed when terminating a child process, the child process becomes a zombie. A zombie process is a process that has terminated but still has an entry in the process table. This entry contains the exit status of the terminated process and is used by the parent process to determine how the child terminated.

### Signature

```c
pid_t wait(int *status)
```

- ``status``: where to store child's exit status, which will be represented with an integer. See the manual for more information on how to interpret this integer. It is nullable, so you can pass `NULL` if you don't need it.


### Warnings!

> Don't forget to include the `sys/wait.h` header file when using this function.

--- 

## <a name="access"></a>`access`

Included in `unistd.h`. This function is used to check whether the calling process can access the file `pathname` in the specified `mode`. It checks the file permissions of the file and returns 0 if the calling process has the specified access rights, or -1 if it does not. If `pathname` is a symbolic link, it is dereferenced (that is, the file it points to is checked).

### Signature

```c
int access(const char *pathname, int mode)
```

- ``pathname``: the file path you want to check.
- ``mode``: can be `F_OK` or a mask consisting of the bitwise `OR` of one or more of `R_OK`, `W_OK`, and `X_OK`. The meanings of these macros are:
	- `R_OK` -> exists with read permissions
	- `W_OK` -> exists with write permissions
	- `X_OK` -> exists with execution permissions
	- `F_OK` -> existence of file

### Warnings!
> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name="open"></a>`open`

Included in `fcntl.h`. The `open()` function shall establish the connection between a file and a file descriptor. It shall create an open file description that refers to a file and a file descriptor that refers to that open file description. The file descriptor is used by other I/O functions to refer to that file. The `path` argument points to a pathname naming the file.

The `open()` function shall return a file descriptor for the named file that is the lowest file descriptor not currently open for that process. The open file description is new, and therefore the file descriptor shall not share it with any other process in the system.

Upon successful completion, the function shall open the file and return a non-negative integer representing the lowest numbered unused file descriptor. Otherwise, -1 shall be returned and errno set to indicate the error. No files shall be created or modified if the function returns -1.

### Signature

```c
int open(const char *path, int oflag, ... );
```

Values for `oflag` are constructed by a bitwise-inclusive `OR` of flags from the list given in [the official documentation](https://pubs.opengroup.org/onlinepubs/007904875/functions/open.html).

### Warnings!
> Don't forget to include the `fcntl.h` header file when using this function.

---

## <a name="read"></a>`read`

Included in `unistd.h`. This function reads data from a file descriptor. The `read()` function shall attempt to read up to `count` bytes from the file associated with the file descriptor `fd` into the buffer pointed to by `buf`. The number of bytes actually read is returned. If the end of the file is reached, 0 shall be returned. If an error occurs, -1 shall be returned and errno set to indicate the error.

On files that support seeking, the read operation shall begin at the current file offset. The file offset shall be incremented by the number of bytes read. The file offset shall not be changed if an error occurs.

### Signature


```c
ssize_t read(int fd, void *buf, size_t count)
```

### Warnings!
> Don't forget to include the `unistd.h` header file when using this function.

---

### close

This function closes a file descriptor, so that it no longer refers to any file and may be reused. The `close()` function shall cause the file descriptor `fd` to refer to no file. Returns 0 on success, or -1 on error. The file descriptor shall be closed and the resources associated with it shall be released.

### Signature

```c
int close(int fd)
```

### Warnings!
> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name="fork"></a>`fork`

This function creates a new process by duplicating the calling process. The new process is referred to as the ***child*** process and the calling process is referred to as the ***parent*** process. The child process and the parent process run in separate memory spaces. At the time of the `fork()` call, both memory spaces have the same content. Memory changes made by the child process do not affect the parent process and vice versa. 

The child process is an exact duplicate of the parent process, except for the following differences:
- The child process has a different process ID (PID) than the parent process. It doesn't match the ID of any existing process group or session.
- The child's parent process ID is the same as the parent's process ID.
- The child does not inherit any pending signals, semaphore adjustments, process-associated record locks, memory locks, resource utilizations, CPU time counters, timers or outstanding asynchronous I/O operations from the parent process.

On success, the `fork()` function returns the child's PID to the parent process and 0 to the child process. On error, -1 is returned to the parent process and no child process is created. 

### Signature

```c
pid_t fork(void)
```

### Warnings!
> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name="waitpid"></a>`waitpid`

This function waits for a specific child process to change state. See the [`wait`](#wait) function for more information.

### Signature

```c
pid_t waitpid(pit_t pid, int *status, int options)
```

- ``pid``: PID of child or -1 for any
- ``status``: exit status
- ``options``: flags

### Warnings!
> Don't forget to include the `sys/wait.h` header file when using this function.

---

## <a name="wait3"></a>`wait3`

This function waits for a child and returns usage statistics.

### Signature

```c
pid_t wait3(int *status, int options, struct rusage *rusage)
```

- ``status``: exit status
- ``options``: flags
- ``rusage``: resource usage struct

### Warnings!
> Don't forget to include the `sys/wait.h` header file when using this function.

---

## <a name="wait4"></a>`wait4`

This function waits for a specific child and gets usage statistics

### Signature

```c
pid_t wait4(pid_t pid, int *status, int options, struct rusage *rusage)
```

- ``pid``: PID of child
- ``status``: exit status
- ``options``: flags
- ``rusage``: usage struct

### Warnings!
> Don't forget to include the `sys/wait.h` header file when using this function.

---

## <a name="signal"></a>`signal`

Included in `signal.h`.  `signal()` sets  the  disposition of the signal `signum` to `handler`, which is either `SIG_IGN`, `SIG_DFL`, or the address of a programmer-defined function (a "signal handler").

If the signal signum is delivered to the process, then one of the following happens:
*  If the disposition is set to `SIG_IGN`, then the signal is ignored.
*  If the disposition is set to `SIG_DFL`, then the default action associated with the signal occurs.
*  If the disposition is set to a function, then first either the disposition is reset to `SIG_DFL`, or the signal  is blocked, and then handler is called with argument signum.  If invocation of the handler caused the signal to be blocked, then the signal is unblocked upon return from the handler.

The signals `SIGKILL` and `SIGSTOP` cannot be caught or ignored.


### Signature

```c
void (*signal(int signum, void(*handler)(int)))(int)

```

- ``signal``: signal number
- ``handler``: function to call

Simple example, because it looks harder than it is:

```c
void handler_signal(int sg)
{
	(void)sig;
	g_signal = SIGINT;

	printf("\n");
	rl_replace_line("", 0);
}

int main(){
	signal(SIGINT, handler_signal);
}
```

### Warnings!
> Don't forget to include the `signal.h` header file when using this function.

> The behavior of signal() varies across UNIX versions, and has also varied historically across different versions of Linux.  Avoid its use: use sigaction(2) instead.


---

### sigaction

Recommended over `signal`. This function provides more control over signal handling. It allows you to specify a signal handler and also set flags for the signal.

The `sigaction()` system call is used to change the action taken by a process on receipt of a specific signal.

The `signum` parameter specifies the signal and can be any valid signal except `SIGKILL` and `SIGSTOP`.

If `act` is non-`NULL`, the new action for signal `signum` is installed from `act`.  If `oldact` is non-`NULL`, the previous action is saved in `oldact`.

The `sigaction` structure is defined as something like:

```c
struct sigaction {
	void     (*sa_handler)(int);
	void     (*sa_sigaction)(int, siginfo_t *, void *);
	sigset_t   sa_mask;
	int        sa_flags;
	void     (*sa_restorer)(void);
};
```

### Signature

```c
int sigaction(int signum, const struct sigaction *act, struct sigaction *oldact)
```

- ``signum``: signal number.
- ``act``: new handler.
- ``oldact``: stores previous handler.

### Warnings!
> Don't forget to include the `signal.h` header file when using this function.

### List of standard Unix signals


Linux supports the standard signals listed below.  The second column of the table indicates which standard (if any) specified the signal: "P1990" indicates that the signal is described in the original POSIX.1-1990 standard; "P2001" indicates that the signal was added in SUSv2 and POSIX.1-2001.

| Signal    | Standard | Action | Comment |
|-----------|----------|--------|---------|
| `SIGABRT  ` | P1990    | Core   | Abort signal from abort(3) |
| `SIGALRM  ` | P1990    | Term   | Timer signal from alarm(2) |
| `SIGBUS   ` | P2001    | Core   | Bus error (bad memory access) |
| `SIGCHLD  ` | P1990    | Ign    | Child stopped or terminated |
| `SIGCLD   ` | -        | Ign    | A synonym for SIGCHLD |
| `SIGCONT  ` | P1990    | Cont   | Continue if stopped |
| `SIGEMT   ` | -        | Term   | Emulator trap |
| `SIGFPE   ` | P1990    | Core   | Erroneous arithmetic operation |
| `SIGHUP   ` | P1990    | Term   | Hangup detected on controlling terminal or death of controlling process |
| `SIGILL   ` | P1990    | Core   | Illegal Instruction |
| `SIGINFO  ` | -        |        | A synonym for SIGPWR |
| `SIGINT   ` | P1990    | Term   | Interrupt from keyboard |
| `SIGIO    ` | -        | Term   | I/O now possible (4.2BSD) |
| `SIGIOT   ` | -        | Core   | IOT trap. A synonym for SIGABRT |
| `SIGKILL  ` | P1990    | Term   | Kill signal |
| `SIGLOST  ` | -        | Term   | File lock lost (unused) |
| `SIGPIPE  ` | P1990    | Term   | Broken pipe: write to pipe with no readers; see pipe(7) |
| `SIGPOLL  ` | P2001    | Term   | Pollable event (Sys V); synonym for SIGIO |
| `SIGPROF  ` | P2001    | Term   | Profiling timer expired |
| `SIGPWR   ` | -        | Term   | Power failure (System V) |
| `SIGQUIT  ` | P1990    | Core   | Quit from keyboard |
| `SIGSEGV  ` | P1990    | Core   | Invalid memory reference |
| `SIGSTKFLT` | -        | Term   | Stack fault on coprocessor (unused) |
| `SIGSTOP  ` | P1990    | Stop   | Stop process |
| `SIGTSTP  ` | P1990    | Stop   | Stop typed at terminal |
| `SIGSYS   ` | P2001    | Core   | Bad system call (SVr4); see also seccomp(2) |
| `SIGTERM  ` | P1990    | Term   | Termination signal |
| `SIGTRAP  ` | P2001    | Core   | Trace/breakpoint trap |
| `SIGTTIN  ` | P1990    | Stop   | Terminal input for background process |
| `SIGTTOU  ` | P1990    | Stop   | Terminal output for background process |
| `SIGUNUSED` | -        | Core   | Synonymous with SIGSYS |
| `SIGURG   ` | P2001    | Ign    | Urgent condition on socket (4.2BSD) |
| `SIGUSR1  ` | P1990    | Term   | User-defined signal 1 |
| `SIGUSR2  ` | P1990    | Term   | User-defined signal 2 |
| `SIGVTALRM` | P2001    | Term   | Virtual alarm clock (4.2BSD) |
| `SIGXCPU  ` | P2001    | Core   | CPU time limit exceeded (4.2BSD); see setrlimit(2) |
| `SIGXFSZ  ` | P2001    | Core   | File size limit exceeded (4.2BSD); see setrlimit(2) |
| `SIGWINCH ` | -        | Ign    | Window resize signal (4.3BSD, Sun) |



The signals `SIGKILL` and `SIGSTOP` cannot be caught, blocked, or
ignored.

---

## <a name="sigemptyset"></a>`sigemptyset`

Initializes the signal set given by `set` to empty, with all signals excluded from the set. Returns 0 on success and -1 on error.

### Signature

```c
int sigemptyset(sigset_t *set)
```

- ``set``: signal set to initialize

### Warnings!

> Don't forget to include the `signal.h` header file when using this function.

> The `sigset_t` type is defined in `signal.h`. It is an opaque data type used to represent a set of signals. The actual representation of the `sigset_t` type is implementation-defined, but it is typically implemented as a bit vector, where each bit represents a signal. The size of the `sigset_t` type is implementation-defined, but it is typically the same size as an integer or long integer.

> Objects of type `sigset_t` must be initialized by a call to either `sigemptyset()` or `sigfillset()` before being passed to functions like `sigaddset()`

---

## <a name="sigaddset"></a>`sigaddset`

Adds a signal `signum` to a signal `set`. Returns 0 on success and -1 on error.

### Signature

```c
int sigaddset(sigset_t *set, int signum)
```

- ``set``: signal set 
- ``signum``: signal to add

### Warnings!

> Don't forget to include the `signal.h` header file when using this function.

> Objects of type `sigset_t` must be initialized by a call to either `sigemptyset()` or `sigfillset()` before being passed to functions like `sigaddset()`


---

## <a name="kill"></a>`kill`

Sends a signal to a process. The kill() system call can be used to send any signal to any process group or process.

- If `pid` is positive, then signal `sig` is sent to the process with the ID specified by `pid`.

- If `pid` equals 0, then `sig` is sent to every process in the process group of the calling process.

- If `pid` equals -1, then `sig` is sent to every process for which the calling process has permission to send signals, except for process 1 (init), but see below.

- If `pid` is less than -1, then `sig` is sent to every process in the process group whose ID is `-pid`.

- If `sig` is 0, then no signal is sent, but existence and permission checks are still performed; this can be used to check for the existence of a process ID or process group ID that the caller is permitted to signal.

For a process to have permission to send a signal, it  must  either  be  privileged  (under  Linux:  have  the CAP_KILL  capability  in  the  user  namespace of the target process), or the real or effective user ID of the sending process must equal the real or saved set-user-ID of the target process.  In the case  of  SIGCONT,  it suffices  when  the sending and receiving processes belong to the same session.  (Historically, the rules were different).

On success (at least one signal was sent), zero is returned.  On error, -1 is returned, and `errno` is set to indicate the error.

### Signature

```c
int kill(pid_t pid, int sig)
```

- ``pid``: target process
- ``sig``: signal to send

### Warnings!

> Don't forget to include the `signal.h` header file when using this function.

> `pid_t` is a type used for storing process IDs, process group IDs, and session IDs. It is a signed integer type.

---

## <a name="exit"></a>`exit`

The `exit()` function causes normal process termination and the least significant byte of status (i.e., `status & 0xFF`) is returned to the parent (see `wait`(2) man page).

All functions registered with `atexit` and `on_exit` are called, in the reverse order of their registration. (It  is  possible for one of these functions to use `atexit` or `on_exit` to register an additional function to be executed during exit processing; the new registration is added to the front of  the  list  of  functions that  remain  to be called.) If one of these functions does not return (e.g., it calls `_exit`, or kills itself with a signal), then none of the remaining functions is called, and further exit processing (in  particular, flushing of `stdio` streams) is abandoned. If a function has been registered multiple times using `atexit` or `on_exit`, then it is called as many times as it was registered.

The C standard specifies two constants, EXIT_SUCCESS and EXIT_FAILURE, that may be passed to `exit()` to indicate successful or unsuccessful termination, respectively. The `exit()` function does not return.

### Signature

```c
void exit(int status)
```

- ``status``: exit status code

### Warnings!

> Don't forget to include the `stdlib.h` header file when using this function.



---

## <a name="getcwd"></a>`getcwd`

The `getcwd()` function copies an absolute pathname of the current working directory to the array pointed to by `buf`, which is of length `size`.

If the length of the absolute pathname of the current working directory, including the terminating null  byte, exceeds `size` bytes, `NULL` is returned, and `errno` is set to `ERANGE`; an application should check for this error, and allocate a larger buffer if necessary.

As an extension to the POSIX.1-2001 standard, glibc's `getcwd()` allocates the buffer dynamically  using `malloc` if `buf` is `NULL`. In this case, the allocated buffer has the length size unless size is zero, when `buf` is allocated as big as necessary. The caller should `free` the returned buffer.

- On success, returns a pointer to a string containing the pathname of the current working directory. This is the same value as `buf`.

- On failure, these functions return `NULL`, and `errno` is set to indicate the error. The contents of the array pointed to by buf are undefined on error.

### Signature

```c
char *getcwd(char *buf, size_t size)
```

- ``buf``: buffer to store path
- ``size``: buffer size

### Warnings!

> Don't forget to include the `unistd.h` header file when using this function.


---

## <a name="chdir"></a>`chdir`

`chdir()` changes the current working directory of the calling process to the directory specified in `path`.

On success, zero is returned.  On error, -1 is returned, and `errno` is set to indicate the error.

### Signature

```c
int chdir(const char *path)
```

- ``path``: directory to change to

### Warnings!

> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name="stat"></a>`stat`

This function returns information about a file pointed to by `pathname`, in the buffer pointed to by `statbuf`. No permissions are required on the file itself, but execute (search) permission is required on all of the directories in `pathname` that lead to the file.

On success, zero is returned.  On error, -1 is returned, and `errno` is set to indicate the error.

### Signature

```c
int stat(const char *pathname, struct stat *statbuf)
```

- ``pathname``: file path 
- ``statbuf``: output buffer


The following is info on the `stat` structure, which is defined in `sys/stat.h`:

```c
 struct stat {
           dev_t      st_dev;      /* ID of device containing file */
           ino_t      st_ino;      /* Inode number */
           mode_t     st_mode;     /* File type and mode */
           nlink_t    st_nlink;    /* Number of hard links */
           uid_t      st_uid;      /* User ID of owner */
           gid_t      st_gid;      /* Group ID of owner */
           dev_t      st_rdev;     /* Device ID (if special file) */
           off_t      st_size;     /* Total size, in bytes */
           blksize_t  st_blksize;  /* Block size for filesystem I/O */
           blkcnt_t   st_blocks;   /* Number of 512 B blocks allocated */

           /* Since POSIX.1-2008, this structure supports nanosecond
              precision for the following timestamp fields.
              For the details before POSIX.1-2008, see VERSIONS. */

           struct timespec  st_atim;  /* Time of last access */
           struct timespec  st_mtim;  /* Time of last modification */
           struct timespec  st_ctim;  /* Time of last status change */

       #define st_atime  st_atim.tv_sec  /* Backward compatibility */
       #define st_mtime  st_mtim.tv_sec
       #define st_ctime  st_ctim.tv_sec
       };
```

### Warnings!

> Don't forget to include the `sys/stat.h` header file when using this function.

---

### lstat

Exactly like ``stat`` but does not follow symlinks. It gives information about the symlink itself.

### Signature

```c
int lstat(const char *pathname, struct stat *statbuf)
```

- ``pathname``: file path
- ``statbuf``: output buffer

### Warnings!

> Don't forget to include the `sys/stat.h` header file when using this function.

---

## <a name="fstat"></a>`fstat`

`fstat()` is identical to `stat()`, except that the file about which information is to be retrieved is specified by the file descriptor `fd`.

### Signature

```c
int fstat(int fd, struct stat *statbuf)
```

- ``fd``: open file descriptor
- ``statbuf``: output buffer

### Warnings!

> Don't forget to include the `sys/stat.h` header file when using this function.

---

## <a name="unlink"></a>`unlink`

`unlink()` deletes a name from the filesystem. If that name was the last link to a file and no processes have the file open, the file is deleted and the space it was using is made available for reuse.

- If the name was the last link to a file but any processes still have the file open, the file  will  remain  in existence until the last file descriptor referring to it is closed.

- If the name referred to a symbolic link, the link is removed.

- If the name referred to a socket, FIFO, or device, the name for it is removed but processes which have the object open may continue to use it.

On success, zero is returned.  On error, -1 is returned, and errno is set to indicate the error.

Its use is typical in programs that create temporary files. The file is created with a unique name, and then the name is removed with `unlink()`. This allows the file to be used by other processes, but prevents it from being accessed by name.

### Signature

```c
int unlink(const char *pathname)
```

- ``pathname``: file to remove

### Warnings!

> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name="execve"></a>`execve`

`execve()` executes the program referred to by `pathname`. This causes the program that is currently being run by the  calling  process  to be replaced with a new program, with newly initialized stack, heap, and (initialized and uninitialized) data segments.


`execve()` does not return on success, and the text, initialized data, uninitialized data (bss),  and  stack  of the calling process are overwritten according to the contents of the newly loaded program. On error -1 is returned, and errno is set to indicate the error


### Signature

```c
int execve(const char *pathname, char *const argv[], char *const envp[])
```

- ``pathname``: `pathname` must be either a binary executable, or a script starting with a line of the form:
```c
#!interpreter [optional-arg]
```

- ``argv``: `argv` is an array of pointers to strings passed to the new program as its command-line arguments. By convention,  the  first  of these strings (i.e., `argv[0]`) should contain the filename associated with the file being executed. **The `argv` array must be terminated by a null pointer**. (Thus, in the new program, `argv[argc]` will be a null pointer.)
- ``envp``: `envp` is an array of pointers to strings, conventionally of the form `key=value`, which are passed as the environment of the new program. **The `envp` array must be terminated by a null pointer**.

### Warnings!

> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name ="dup"></a>`dup`

The `dup()` system call allocates a new file descriptor that refers to the same open file description as the descriptor `oldfd`. The new file descriptor number is guaranteed to be the lowest-numbered file descriptor that was unused in the calling process.

After a successful return, the old and new file descriptors may be used interchangeably.  Since the  two  file descriptors refer to the same open file description, they share file offset and file status flags, not only at the time of duplication.

### Signature

```c
int dup(int oldfd)
```

- ``oldf``: descriptor to duplicate

### Warnings!

> Don't forget to include the `unistd.h` header file when using this function.


---

## <a name="dup2"></a>`dup2`

The `dup2()` system call **performs the same task** as `dup()`, but instead of using the lowest-numbered  unused  file descriptor, it uses the file descriptor number specified in `newfd`. In other words, the file descriptor `newfd` is adjusted so that it now refers to the same open file description as `oldfd`.

- If the file descriptor `newfd` was previously open, it is closed before being reused;  the  close  is  performed silently (i.e., any errors during the close are not reported by `dup2()`).

The steps of closing and reusing the file descriptor `newfd` are performed atomically.  This is important, because trying to implement equivalent functionality using `close()` and `dup()` would be subject  to  race  conditions,  whereby `newfd` might be reused between the two steps. Such reuse could happen because the main program is interrupted by a signal handler that allocates a file descriptor, or because a parallel thread allocates a file descriptor.

Note the following points:

- If `oldfd` is not a valid file descriptor, then the call fails, and `newfd` is not closed.

- If `oldfd` is a valid file descriptor, and `newfd` has the same value as `oldfd`, then `dup2()` does nothing, and returns `newfd`.

```c
int dup2(int oldfd, int newfd)
```

- ``oldfd``: original descriptor
- ``newfd``: target descriptor

### Warnings!

> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name="pipe"></a>`pipe`

`pipe()` creates a pipe, a unidirectional data channel that can be used for interprocess communication.  The array `pipefd` is used to return two file descriptors referring to the ends of the pipe. `pipefd[0]` refers to the *read* end of the pipe. `pipefd[1]` refers to the *write* end of the pipe. *Data written to the write end of the pipe is buffered by the kernel until it is read from the read end of the pipe*. For further details, see the man page.

### Signature

```c
int pipe(int pipefd[2])
```

- ``pipefd[0]``: read end
- ``pipefd[1]``: write end

### Warnings!

> Don't forget to include the `unistd.h` header file when using this function.

---

## <a name="opendir"></a>`opendir`

The `opendir()` function opens a directory stream corresponding to the directory name, and returns a pointer to the directory stream. The stream is positioned at the first entry in the directory. The `opendir()`  function returns a pointer to the directory stream.  On error, `NULL` is returned, and `errno` is set to indicate the error.

A directory stream is a pointer to an internal (opaque) structure used by the operating system to traverse the contents of a directory entry by entry.

It acts like a file stream (FILE *) but for directory entries instead of file content. Since it is opaque, it can only be accessed through functions like `readdir()`, or `rewinddir()`.

### Signature

```c
DIR *opendir(const char *name)
```

- ``name``: directory path

### Warnings!

> Don't forget to include the `sys/types.h` header!

> Don't forget to include the `dirent.h` header!


---

## <a name="readdir"></a>`readdir`

The following is a summary of the info taken directly from the man page:

```c

The  readdir()  function  returns a pointer to a dirent structure representing the next directory entry in the
       directory stream pointed to by dirp.  It returns NULL on reaching the end of the directory stream or if an er‐
       ror occurred.

       In the glibc implementation, the dirent structure is defined as follows:

           struct dirent {
               ino_t          d_ino;       /* Inode number */
               off_t          d_off;       /* Not an offset; see below */
               unsigned short d_reclen;    /* Length of this record */
               unsigned char  d_type;      /* Type of file; not supported
                                              by all filesystem types */
               char           d_name[256]; /* Null-terminated filename */
           };

       The only fields in the dirent structure that are mandated by POSIX.1 are d_name and d_ino.  The  other  fields
       are unstandardized, and not present on all systems; 

```

### Signature


```c
struct dirent *readdir(DIR *dirp)
```

- ``dirp``: Directory stream

### Warnings!

> Don't forget to include the `dirent.h` header!


---

## <a name="closedir"></a>`closedir`

 The  `closedir()`  function  closes  the directory stream associated with `dirp`. A successful call to `closedir()` also closes the underlying file descriptor associated with `dirp`.  The directory stream descriptor `dirp` is  not available after this call.

The  `closedir()` function returns 0 on success.  On error, -1 is returned, and `errno` is set to indicate the error.

### Signature

```c
int closedir(DIR *dirp)
```

- ``dirp``: directory stream to close

### Warnings!

> Don't forget to include the `sys/types.h` header!

> Don't forget to include the `dirent.h` header!

---

## <a name="strerror"></a>`strerror`

The `strerror()` function returns a pointer to a string that describes the error code passed in the argument `errnum`,  possibly using the `LC_MESSAGES` part of the current locale to select the appropriate language.

### Signature

```c
char *strerror(int errnum)
```

- ``errnum``: a

### Warnings!

> Don't forget to include the `string.h` header when using this function!

---

## <a name="perror"></a>`perror`

The `perror()` function produces a message on standard error describing the last error encountered during a call to a system or library function.

First  (if `s` is  not `NULL` and `*s` is not a null byte (`'\0'`)), the argument string s is printed, followed by a colon and a blank.  Then an error message corresponding to the current value of errno and a new-line. 

To be of most use, the argument string should include the name of the function that incurred the error.

### Signature


```c
void perror(const char *s)
```

- ``s``: message prefix

### Warnings!

> Don't forget to include the `stdio.h` header when using this function!

---

## <a name="isatty"></a>`isatty`

Checks if a file descriptor refers to a terminal. `isatty()` returns 1 if `fd` is an open file descriptor referring to a terminal; otherwise 0 is returned, and `errno` is set to indicate the error.

### Signature

```c
int isatty(int fd)
```

- ``fd``: file descriptor

### Warnings!

> Don't forget to include the `unistd.h` header when using this function!


---

## <a name="ttyname"></a>`ttyname`

Returns the name of the terminal.

### Signature

```c
char *ttyname(int fd)
```

- ``fd``: file descriptor

### Warnings!

> Don't forget to include the `unistd.h` header when using this function!

---

## <a name="ttyslot"></a>`ttyslot`

Finds the slot of the current user's terminal in some file. The following is directly taken from the man page:

```c
The legacy function ttyslot() returns the index of the current user's entry in some file.

       Now "What file?" you ask.  Well, let's first look at some history.

   Ancient history
       There used to be a file /etc/ttys in UNIX V6, that was read by the init(1) program to find out what to do with
       each  terminal  line.   Each  line  consisted of three characters.  The first character was either '0' or '1',
       where '0' meant "ignore".  The second character denoted the terminal: '8' stood for  "/dev/tty8".   The  third
       character was an argument to getty(8) indicating the sequence of line speeds to try ('-' was: start trying 110
       baud).  Thus a typical line was "18-".  A hang on some line was solved by changing the '1' to a '0', signaling
       init, changing back again, and signaling init again.

       In  UNIX V7  the format was changed: here the second character was the argument to getty(8) indicating the se‐
       quence of line speeds to try ('0' was: cycle through 300-1200-150-110 baud; '4' was for  the  on-line  console
       DECwriter) while the rest of the line contained the name of the tty.  Thus a typical line was "14console".

       Later systems have more elaborate syntax.  System V-like systems have /etc/inittab instead.

```

If  successful,  this function returns the slot number.  On error (e.g., if none of the file descriptors 0, 1, or 2 is associated with a terminal that occurs in this data base) it returns 0 on UNIX V6 and V7 and  BSD-like systems, but -1 on System V-like systems.

### Signature

```c
int ttyslot(void)
```

### Warnings!

> Don't forget to include the `unistd.h` header when using this function!



---

### ioctl

Performs device-specific operations

```c
int ioctl(int fd, unsigned long request, ...)
```

- ``fd``: device descriptor
- ``request``: operation code

---

### getenv

Gets the value of an enviroment variable

```c
char *getenv(const char *name)
```

- ``name``: name of the variable

---

### tcsetattr

Sets terminal attributes

```c
int tcsetattr(int fd, int optional_actions, const struct termios *termios_p)
```

- ``fd``: terminal descriptor
- ``optional_actions``: timing of change
- ``termios_p``: new settings

---

### tcgetattr

Gets terminal attributes

```c
int tcgetattr(int fd, struct termios *termios_p)
```

- ``fd``: terminal descriptor
- ``termios_p``: buffer for settings

---

### tgetent

Initializes the termcap entry

```c
int tgetent(char *bp, const char *name)
```

- ``bp``: buffer to store data
- ``name``: terminal name

---

### tgetflag

Gets a boolean flag from termcap

```c
int tgetent(char *id)
```

- ``id``: capability ID

---

### tgetnum

Gets a numeric value from termcap

```c
int tgetnum(char *id)
```

- ``id``: capability ID

---

### tgetstr

Gets a string value from termcap

```c
int tgetstr(char *id, char **area)
```

- ``id``: capability ID
- ``area``: pointer to buffer pointer

---

### tgoto

Computes cursor motion string

```c
char *tgoto(const char *cap, int col, int row)
```

- ``cap``: capability string
- ``col``: column
- ``row``: row

---

# tputs

Outputs a string with padding

```c
int tputs(const char *str, int affcnt, int (*putc)(int))
```

- ``str``: string to output
- ``affcnt``: number of affected lines
- ``putc``: output function
