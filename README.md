*This project has been created as part of the 42 curriculum by ibendris.*

# get_next_line
        
## Description

**get_next_line** is a C function that reads a file descriptor and returns **one line per call**, including the terminating `\n` (except for the last line if the file does not end with `\n`).

```c
char *get_next_line(int fd);
```

- Returns the line that was read.
- Returns `NULL` when there is nothing left to read, or if an error occurs.
- Works with regular files and with standard input.
- Allowed external functions: `read`, `malloc`, `free`.
- The size of each `read()` call is set at compile time with `-D BUFFER_SIZE=n`.

The goal of the project is to learn about **static variables**, **file descriptors**, **buffered reading**, and **dynamic memory management** in C.

### Files

| File | Content |
|------|---------|
| `get_next_line.c` | Main function and its static helpers |
| `get_next_line_utils.c` | Helper functions (string length, search, join, etc.) |
| `get_next_line.h` | Prototypes, includes, default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | Bonus: multiple file descriptors |
| `get_next_line_utils_bonus.c` | Bonus helpers |
| `get_next_line_bonus.h` | Bonus header |

## Instructions

### Compilation

With a custom buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Without the flag (a default value is defined in `get_next_line.h`):

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

Bonus:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

Each returned line is allocated with `malloc`, so the caller must `free` it.

## Algorithm

### Idea

A `read()` call returns `BUFFER_SIZE` bytes, which almost never match the length of a line. A single read may contain half a line, exactly one line, or several lines. So the function keeps the leftover bytes between calls in a **static variable** (the *stash*).

### Steps of each call

1. **Check input.** If `fd < 0` or `BUFFER_SIZE <= 0`, return `NULL`.
2. **Fill the stash.** While the stash does not contain a `\n`, call `read()` into a temporary buffer of `BUFFER_SIZE + 1` bytes, then append it to the stash. Stop when a `\n` appears or when `read()` returns `0` (end of file). If `read()` returns `-1`, free everything and return `NULL`.
3. **Extract the line.** Copy everything from the start of the stash up to and including the first `\n` (or up to the end if there is no `\n`).
4. **Update the stash.** Keep only what comes after the line, and free the old stash. If nothing remains, the stash is set to `NULL`.
5. **Return the line.** If the line is empty, return `NULL`.

### Concrete trace

File content: `ab\ncd\n` with `BUFFER_SIZE = 4`.

| Call | Stash before | `read()` returns | Stash after reading | Line returned | Stash after |
|------|--------------|------------------|---------------------|---------------|-------------|
| 1 | `NULL` | `"ab\nc"` | `"ab\nc"` (has `\n`, stop) | `"ab\n"` | `"c"` |
| 2 | `"c"` | `"d\n"` | `"cd\n"` (has `\n`, stop) | `"cd\n"` | `NULL` |
| 3 | `NULL` | `0` (EOF) | `NULL` | none | `NULL` → returns `NULL` |

### Why it works for any BUFFER_SIZE

- **`BUFFER_SIZE = 1`**: one byte per `read()`. The loop runs many times but the logic is identical.
- **`BUFFER_SIZE = 9999` or `10000000`**: one read may contain many lines. Only the first is returned, and the rest stays in the stash for the next calls.
- The function never reads the whole file at once. It stops reading as soon as a `\n` is in the stash.

### Memory management

- Each `read()` uses a temporary buffer that is freed before returning.
- The stash is freed and replaced each time it is trimmed.
- On error or EOF, everything is freed so there are no leaks.

## Bonus

The bonus version handles **multiple file descriptors at the same time** with **one static variable**: an array of stashes indexed by file descriptor.

```c
static char	*text[1024];
```

Calls can alternate between fd 3, 4, and 5 without losing the reading state of any of them, because each fd has its own stash.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- `man 2 open`, `man 2 close`
- [Static variables in C (GeeksforGeeks)](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File descriptors (Wikipedia)](https://en.wikipedia.org/wiki/File_descriptor)

### Use of AI

AI was used as a learning and review tool, not to write the project code:

- To explain concepts (static variables, file descriptors, how `read()` behaves with different buffer sizes).
- To help understand and trace the algorithm step by step.
- To suggest edge cases to test (empty file, no trailing `\n`, `BUFFER_SIZE` of 1 and very large values, invalid fd).
- To help write this README.

All code was written, tested, and understood by me.