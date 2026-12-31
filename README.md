*This project has been created as part of the 42 curriculum by mojarone.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor.

```c
char	*get_next_line(int fd);
```

Each call returns the next line, including the terminating `\n`, except when the end of the file is reached and the last line has no `\n`. It returns `NULL` when there is nothing left to read or when an error occurs. The goal of the project is to learn about static variables, dynamic memory and buffered reading.

## Instructions

### Files

- `get_next_line.c`: the main function and its line-handling logic
- `get_next_line_utils.c`: helper functions (`ft_strlen`, `ft_strchr`, `ft_calloc`, `ft_strjoin`, `ft_substr`)
- `get_next_line.h`: prototypes and the default `BUFFER_SIZE`

### Compilation

Add your own `main.c` for testing, then run:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl
```

`BUFFER_SIZE` sets how many bytes each `read()` call requests.

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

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

The caller must `free()` every returned line.

## Algorithm

The function keeps the data that was read but not yet returned in a static buffer (the "stash").

1. Read up to `BUFFER_SIZE` bytes and append them to the stash.
2. Repeat until the stash contains a `\n`, or `read()` returns 0 (end of file).
3. Copy the stash up to and including the first `\n` into a new string: this is the returned line.
4. Keep the remaining characters in the stash for the next call.
5. On a read or allocation error, free the stash and return `NULL`.

### Why this approach

- A local variable is lost when the function returns, and global variables are forbidden. A static variable keeps the leftover data between calls.
- Reading stops as soon as a full line is available, so the whole file is never loaded in advance.
- It works with any `BUFFER_SIZE`: a small one needs more `read()` calls, and a large one leaves more data in the stash.

One limitation: with a very small `BUFFER_SIZE` and a very long line, repeatedly reallocating and copying the stash becomes slow (quadratic time).

## Resources

- `man 2 read`, `man 2 open`, `man 3 malloc`
- [Static variables in C](https://en.cppreference.com/w/c/language/storage_duration)
- `youtube , google`

### AI usage

AI was used as a learning and review tool for the following:

- **System calls:** understanding how `open()` and `read()` work, including file descriptors, return values and how the file offset advances between successive reads.
- **Kernel internals:** understanding the relationship between a process, its file descriptor table, `struct file` (open file description) and the inode.
- **Code review:** reviewing the implementation to identify potential errors, such as memory leaks and unchecked allocations.