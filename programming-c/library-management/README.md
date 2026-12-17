# Library Record Manager

A menu-driven C program that keeps records of authors and books. You can add, search and delete records. They are saved to `library.txt` on exit and loaded again on the next run.

It covers dynamic arrays of structs, bubble sort, binary search and text files.

| File | Contents |
|---|---|
| `library.c` | Main program and functions |
| `author.h`, `book.h`, `writes.h` | Data structures and function declarations |

## Running it

```bash
gcc library.c -o library
./library
```
