*This project was created as part of the 42 curriculum by vaperron.*

# get_next_line

## Description

**get_next_line** is a C programming project from the 42 curriculum. The objective is to write a function that returns a line read from a given file descriptor, one line at a time, on each subsequent call. 

This project introduces the concept of **static variables** in C, as well as dynamic memory management, file descriptor I/O operations (`read`), and handling edge cases such as varying buffer sizes, empty files, and files without a trailing newline.

### Features
- **Mandatory part:** Reads sequentially from a single file descriptor (`get_next_line.c`, `get_next_line.h`, `get_next_line_utils.c`).
- **Bonus part:** Manages multiple file descriptors simultaneously without losing the reading thread of each (`get_next_line_bonus.c`, `get_next_line_bonus.h`, `get_next_line_utils_bonus.c`), supporting up to 1024 concurrent file descriptors via an array of static pointers (`static char *leftover[1024]`).

---

## Instructions

This project does not include a `main` function or a `Makefile` by default. To test it, you must compile the source files alongside your own test `main.c`.

### Compilation

You can define the buffer size at compile time using the `-D BUFFER_SIZE=<n>` flag. If omitted, it defaults to `42` (as defined in the header files).

**Mandatory version:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Bonus version (multiple file descriptors):**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

### Usage Example

Create a simple `main.c` to test reading from a file:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

Run the compiled program:
```bash
./gnl
```

---

## Algorithm Explanation and Justification

The algorithm relies on a **static leftover buffer** paired with an **incremental read-and-append loop**:

1. **Validation & Leftover Recovery (`get_next_line`)**:
   - The function first validates the file descriptor (`fd < 0`, and `fd >= 1024` in the bonus) and ensures `BUFFER_SIZE > 0`.
   - It measures the length of any unread data stored in the `static char *leftover` pointer from the previous call.
   - A buffer `str` is allocated with size `BUFFER_SIZE + siz + 1`. Any existing `leftover` content is copied into the beginning of `str`, and `leftover` is cleared with `ft_bzero`.

2. **Reading & Incremental Growth (`loop1`)**:
   - An initial `read()` populates `str` starting immediately after the recovered leftover data. If `read()` returns `<= 0` and there was no leftover data (`siz == 0`), the function frees `str` and returns `NULL` (EOF or error).
   - `loop1` repeatedly checks for a newline (`\n`) using `nl_check`. If no newline is found and the previous read filled the buffer (`fs == BUFFER_SIZE`), the current content of `str` is backed up into a temporary buffer `temp`, `str` is freed and reallocated with an additional `BUFFER_SIZE` bytes, and `read()` appends the next chunk directly to the end of `str`.

3. **Newline Detection & Remainder Preservation (`nl_check` & `leftover_alloc`)**:
   - `ft_strchr` scans `str` for the first occurrence of `\n`.
   - If found, the characters following `\n` are counted, and `leftover_alloc` frees the previous `leftover` memory and allocates exact space for the remainder.
   - The characters after `\n` are copied into `*leftover`, and `str` is null-terminated immediately after the `\n` character so that only the complete line is returned to the caller.

### Justification
- **Memory Precision**: By storing only the exact remainder after `\n` in `leftover` and allocating only what is needed on each chunk read, the function avoids keeping oversized, unused buffers in memory between calls.
- **Direct Accumulation**: Appending directly into `str + siz` avoids extra string-joining helper functions (`ft_strjoin`), keeping the utility footprint minimal (`ft_strlcpy`, `ft_strlen`, `ft_bzero`, and `ft_strchr`).
- **Bonus Scalability**: Extending `static char *leftover` to `static char *leftover[1024]` allows O(1) lookup per file descriptor with minimal code duplication between the mandatory and bonus implementations.

---

## Resources

### References
- [Linux Programmer's Manual — `read(2)`](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux Programmer's Manual — `open(2)`](https://man7.org/linux/man-pages/man2/open.2.html)
- [GNU C Manual — Static Variables](https://www.gnu.org/software/gnu-c-manual/gnu-c-manual.html#Storage-Class-Specifiers)
- [42 Docs — get_next_line](https://harm-smits.github.io/42docs/projects/get_next_line)

### AI Usage
AI (Gemini) was used in this project for the following tasks:
- **Documentation**: Generating and structuring this `README.md` file based on the project source code (`get_next_line.c`, `get_next_line.h`, `get_next_line_utils.c`, and their bonus counterparts) and the 42 curriculum guidelines.