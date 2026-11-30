*This project has been created as part of the 42 curriculum by asidki.*

# get_next_line

## Description

`get_next_line` is a foundational programming project in the 42 curriculum. The primary objective is to code a C function that reads and returns a single line (terminated by a newline character `\n` or EOF `\0`) from a file descriptor (`fd`) upon each call.

The project is structured into two main components:

- **Mandatory Part:** Implements line-by-line reading from a single file descriptor using a single static string buffer (`char *stash`).
- **Bonus Part:** Extends the architecture to manage **multiple file descriptors simultaneously** without mixing, losing, or overwriting unread buffer data across calls, using a static linked list (`t_list *head_stash`).

---

## Algorithm Explanation & Justification

### Mandatory Part: Static String Buffer Algorithm

In the mandatory part, `get_next_line` retains unread data across function invocations using a single static pointer: `static char *stash`.

1. **Buffered Reading Loop (`read_until_nl`):** A temporary buffer of size `BUFFER_SIZE + 1` is allocated. The `read()` system call reads up to `BUFFER_SIZE` bytes per iteration. The buffer is null-terminated and concatenated (`ft_strjoin`) with the existing `stash` until `stash` contains a newline character (`\n`), `read()` returns `0` (EOF), or `read()` returns `-1` (read error).

2. **Line Extraction (`get_clean_line`):** Scans `stash` up to the first newline character `\n` (inclusive) or null terminator `\0`. It allocates and extracts the complete line (including `\n` if present) into `clean_line` using `ft_substr` and returns it to the caller. If `stash` is empty or `NULL`, it returns `NULL`.

3. **Stash Trimming (`save_the_remain`):** Identifies the starting index of any remaining unread bytes immediately following the extracted line's `\n`. If leftover characters exist, it allocates a new substring using `ft_substr` for the remaining data, updates `stash` to point to this new memory block, and frees the old `stash`. If no remaining characters exist, it frees `stash` and sets `*stash = NULL`.

4. **Error & Memory Protection:** If `read()` encounters an error or `malloc()` fails, any previously allocated `stash` is freed and set to `NULL` to prevent memory leaks.

#### Mandatory Algorithm Justification

- **Minimal Memory Overhead:** For single-stream reading, maintaining a single static pointer avoids the allocation overhead of dynamic list nodes.
- **Separation of Responsibilities:** Dividing line extraction (`get_clean_line`) and leftover management (`save_the_remain`) into separate functions makes the algorithm easier to understand, maintain, and debug.
- **Safe Memory Management:** Keeping track of the original stash pointer before replacing it ensures that the previous heap allocation is freed safely without triggering Use-After-Free or Double Free errors.

---

### Bonus Part: Static Linked List Multi-FD Algorithm

In the bonus part, `get_next_line` handles multiple open file descriptors concurrently by maintaining a static head pointer to a singly linked list: `static t_list *head_stash`.

Each list node stores a file descriptor and its unread buffer:

```c
typedef struct s_list
{
    int             fd;
    char            *stash;
    struct s_list   *next;
}   t_list;
```

1. **Per-FD Node Lookup & Allocation (`get_node`):** When `get_next_line(fd)` is called, it traverses `head_stash` searching for a node matching `curr->fd == fd`. If found, that node is returned. If no node exists for the given file descriptor, a new node is allocated, initialized with `new_node->fd = fd` and `new_node->stash = NULL`, and prepended to `head_stash`.

2. **Isolated Reading (`read_until_nl`):** `read_until_nl` operates specifically on `node->stash` for the active `fd`, appending read chunks independently of other open file descriptors.

3. **Line Extraction & Stash Update (`clean_line_and_save_remain`):** Combines line extraction and stash trimming into a single function. It scans `node->stash` up to the first newline character `\n` (inclusive) or null terminator `\0`, then extracts the complete line using `ft_substr`. After extracting the line, it identifies any remaining unread bytes. If leftover characters exist, it allocates a new substring, updates `node->stash`, and frees the original stash. If no remaining characters exist, it frees the stash and sets `node->stash = NULL`.

4. **Node Unlinking & Deallocation (`free_node`):** When a node no longer has unread data and must be removed, `free_node` searches `head_stash`, unlinks the matching node from the linked list, frees its allocated memory, and updates the pointer links. This prevents unused nodes from remaining in static storage.

#### Bonus Algorithm Justification

- **Dynamic File Descriptor Handling:** Unlike fixed-size array approaches, a linked list dynamically allocates nodes only for active file descriptors. It avoids arbitrary array size limits and scales memory consumption according to the number of tracked file descriptors.
- **Interleaved Read Integrity:** Each file descriptor holds its own isolated `stash` buffer. Calling `get_next_line(3)`, then `get_next_line(4)`, then `get_next_line(3)` preserves the read offset and buffer state of both file descriptors without interference.
- **Combined Processing:** Merging line extraction and stash trimming into `clean_line_and_save_remain` keeps both operations together, simplifying the bonus implementation while maintaining independent buffer management for each file descriptor.
- **Memory Management:** Unlinking and freeing nodes when their buffers are no longer needed prevents stale node structures from accumulating.

---

## Instructions

### Mandatory Part Instructions

#### Compilation

Compile the mandatory C files (`get_next_line.c`, `get_next_line_utils.c`) together with your test program, passing the `BUFFER_SIZE` macro definition:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl_mandatory
```

#### Code Example (Single File Descriptor)

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test_mandatory.txt", O_RDONLY);
    if (fd < 0)
    {
        perror("Error opening file");
        return (1);
    }
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

---

### Bonus Part Instructions

#### Compilation

Compile the bonus C files (`get_next_line_bonus.c`, `get_next_line_utils_bonus.c`) together with your test program, passing the `BUFFER_SIZE` macro definition:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl_bonus
```

#### Code Example (Multiple File Descriptors Interleaved)

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line_bonus.h"

int main(void)
{
    int     fd1;
    int     fd2;
    int     fd3;
    char    *line;

    fd1 = open("file1.txt", O_RDONLY);
    fd2 = open("file2.txt", O_RDONLY);
    fd3 = open("file3.txt", O_RDONLY);
    if (fd1 < 0 || fd2 < 0 || fd3 < 0)
        return (1);

    // Read line 1 from file 1
    if ((line = get_next_line(fd1)))
    {
        printf("FD1 Line 1: %s", line);
        free(line);
    }

    // Read line 1 from file 2
    if ((line = get_next_line(fd2)))
    {
        printf("FD2 Line 1: %s", line);
        free(line);
    }

    // Read line 1 from file 3
    if ((line = get_next_line(fd3)))
    {
        printf("FD3 Line 1: %s", line);
        free(line);
    }

    // Read line 2 from file 1
    if ((line = get_next_line(fd1)))
    {
        printf("FD1 Line 2: %s", line);
        free(line);
    }

    close(fd1);
    close(fd2);
    close(fd3);
    return (0);
}
```

---

## Resources

### References

- **42 Subject PDF (`en.subject.pdf`):** Project requirements for `get_next_line`.
- **C Library Documentation:** `read(2)`, `malloc(3)`, `free(3)`, `open(2)`, and `close(2)`.

### AI Usage Declaration

AI (Gemini Notebook) was used during this project strictly for searching and referencing documentation, C programming concepts, and Unix system functions.
