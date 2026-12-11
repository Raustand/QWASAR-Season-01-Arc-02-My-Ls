# Welcome to My Ls
***

## Task
What is the problem? And where is the challenge?

The objective of **My Ls** is to implement a custom C version of the Unix `ls` utility (`my_ls [-at] [file ...]`) that lists directory contents and file operands in a single-column format (`ls -1`) while supporting hidden file inclusion (`-a`) and modification-time sorting (`-t`).

The primary challenges include:
- Adhering strictly to a minimal set of 9 allowed C/POSIX functions (`malloc`, `free`, `printf`, `write`, `stat`, `lstat`, `opendir`, `closedir`, `readdir`), without using standard helpers like `qsort`, `strlen`, `strcmp`, `strdup`, or `exit`, and without global variables.

- Sorting entries accurately by nanosecond-resolution modification timestamps (`st_mtim.tv_sec` and `st_mtim.tv_nsec`) with an ASCII lexicographical tie-breaker when `-t` is enabled.

- Inspecting symbolic links without dereferencing them via `lstat(2)` so special directories like `/dev` and broken symlinks are handled properly.

- Partitioning multiple command-line operands so non-directory files are displayed before directory contents, while preventing memory leaks across dynamic path allocations and linked lists.

```
## Description
How have you solved the problem?

The project is structured into modular C source and header files compiled via a `Makefile`:

```

1. **Header & Data Structures (`my_ls.h`):** Defines `t_opts` (`all` and `sort_time` flags) and `t_entry` (singly linked list node storing entry name, joined path, `struct timespec mtime`, and `is_dir` status).

2. **Custom String & Path Utilities (`str_utils.c`):** Implements `my_strlen`, `my_strcmp`, `my_strdup`, and `my_path_join` from scratch using only `malloc`.

3. **Merge Sort Engine (`sort.c`):** Implements an $O(n \log n)$ linked-list merge sort (`sort_entries`) that orders entries by `st_mtim.tv_sec` and `st_mtim.tv_nsec` descending when `-t` is active, falling back to ASCII lexicographical order (`my_strcmp`).

4. **Directory & Metadata Operations (`dir_ops.c`):** Reads directory streams with `opendir`/`readdir`, queries file metadata via `lstat`, filters dot-prefixed entries unless `-a` is passed, prints one entry per line, and frees all heap-allocated nodes and strings.

5. **CLI Parsing & Orchestration (`main.c`):** Parses combined or separate flags (`-a`, `-t`, `-at`, `-ta`), defaults to `.` when no operands are supplied, groups non-directory operands before directories, and formats multi-operand directory headers cleanly.

```

## Installation
How to install your project? npm install? make? make re?

Build the `my_ls` executable using the included `Makefile` (which compiles with `-Wall -Wextra -Werror`):

```bash
make re

```
To remove object files or rebuild cleanly from scratch:

```Bash
make clean    # Removes *.o object files
make fclean   # Removes *.o and the my_ls binary

```

## Usage
How does it work?

Run ./my_ls with optional -a and -t flags and zero or more file or directory operands:

```Bash
./my_ls
./my_ls -a
./my_ls -t
./my_ls -at /dev Makefile main.c

```

### The Core Team

Tessoh Tchinda Raustand (raustand_t)

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
