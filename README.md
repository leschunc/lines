*This project has been created as part of the 42 curriculum by leschunc.*

# Description
`get_next_line` is a function that allows users to get one line at a time from a file in c.

In this project we learn how to manage a `buffer` with trivial size to `read` lines that can have different sizes, including bigger and smaller than the buffer. Because only `malloc`, `read` and `free` functions are allowed, we can't control the pointer to the file that `read` reads from. Because of this and the fact that each read is always of `BUFFER_SIZE`, we need to manage leftover information that is in excess within the `buffer` for subsequent `get_next_line` calls.

There is a big emphasis on memory management, state tracking, `static` viariables and control structures.

This is a bonus and a resubmission, the goal is demonstrate an alternative to the double static array approach - mainly for the bonus - in order not to waste memory that is not being used after get_next_line fills up the buffers.

# Instructions
Because there are bonuses and mandatory files at the root of the repository, be careful to compile the right files with a `main`, they are mutually exclusive.
In your program, get a `file descriptor` from a file that is `readable` with the function `open` and then pass it to `get_next_line`. You have to include open with `<fcntl.h>`.

```
#include <fcntl.h>
#include <stdio.h>

int main()
{
    int fd = open("example.txt", O_RDONLY);
    char *line = get_next_line(fd);
    printf("%s", line);
}
```

In the example above the memory allocated for the user is not being free'd, this memory is handed to the user and is their responsability to `free`.

This project provides a way to free the internal buffers when not being used for flexibility, find out how in the headers.

# Resources


1. **[Files](https://www.geeksforgeeks.org/c/basics-file-handling-c/)**

2. **[Buffers](https://www.geeksforgeeks.org/c/buffer-in-c-programming/)**

3. **[Static Variables](https://www.geeksforgeeks.org/c/static-variables-in-c/)**

4. **[Memory Layout](https://www.geeksforgeeks.org/c/memory-layout-of-c-program/)**

```
#include <stdio.h>
int main()
{
    char *ai_usage = 42;
    printf("%c", *ai_usage);
}
```
```
$ cc main.c; ./a.out
$ segmentation fault (core dumped)  ./a.out
```