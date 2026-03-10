_This project has been created as part of the 42 curriculum by ysaikhuj._

# Get Next Line

## Description

The get_next_line project is a fundamental activity in the 42 curriculum designed to teach students how to read data from a file descriptor line by line. The core objective is to create a function that returns a single line from a file, including the terminating newline character (\n), unless the end of the file is reached without one. This project introduces the critical concept of static variables in C, which allow the program to preserve data between successive function calls.

The bonus utilizes a static array of pointers (typically sized 1024). Each index in the array corresponds to a file descriptor, allowing the "reminder" (leftover data) for each specific file to be stored independently.

## Instructions

To use this function in your project, follow these compilation instructions:

### Files to include:

* get_next_line.c

* get_next_line_utils.c

* get_next_line.h

* get_next_line_bonus.c

* get_next_line_utils_bonus.c

* get_next_line_bonus.h

### Compilation Mandatory Part:

Compilations enable with and without adding "-D BUFFER_SIZE=42".

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

### Compilation Bonus Part:

Compilations enable with and without adding "-D BUFFER_SIZE=42".

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c
```

### Function Prototype:

```C
char *get_next_line(int fd);
```

## Algorithm
The algorithm for get_next_line relies on a cycle of reading, storing, and parsing:


* Read and Store: The function uses read() to fetch chunks of data of size BUFFER_SIZE. These chunks are appended to a static variable that persists across function calls.

* Buffer Management: The reading continues until either a newline character (\n) is found within the static buffer or the end of the file (EOF) is reached.
* Extraction: Once a newline is detected, the function allocates memory for the line up to and including the \n, copies it, and prepares it for return.
* Reminder Processing: The "tail" of the data remaining in the static buffer after the newline is saved back into the static variable for the next call, while the memory used for the delivered line is managed to prevent leaks.

### Bonus Part Features:

* Multiple File Descriptors: The function can manage multiple file descriptors at the same time. For example, you can read from FD 3, then FD 4, then back to FD 3, without losing the reading state or data of any of them.

* Single Static Variable: The implementation uses only one static variable to track the states of all file descriptors.

## Resources

### C Documentation: 
* Standard I/O and memory management documentation for read, malloc, and free.


### Static Variables: 
* GeeksforGeeks - Static Variables in C: Detailed explanation of lifetime and visibility.
* Tutorials on memory segments (Data vs Stack vs Heap).

### AI Usage:

* Task: AI was used for logic analysis and debugging assistance.

* Part: Specifically utilized to troubleshoot memory leaks in ft_strjoin and pointer arithmetic errors in the reminder and new_line functions

