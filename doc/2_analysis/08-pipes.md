## Check how pipes work!

The pipes allow the output of one command to be passed as input to another.
For example

```bash
ls | grep ".c"
```

Should give the output of ``ls``to ``grep``, so finally we do a grep into the ls output and filter to only see the .c files

### How can we implement this in C?

We have an easy function, pipe()!

We only need an array!

```c
int tuberia[2];

pipe(tuberia);
```

