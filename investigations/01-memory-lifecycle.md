## Objective

The main objective of this investigation was to understand how a C program behaves during execution from a perspective that allows us to inspect and control its execution flow.

GDB was selected as the primary debugging tool for two reasons: previous exposure to the debugger without fully understanding its capabilities, and its usefulness for developing hypotheses, setting breakpoints, inspecting memory addresses and values, examining stack frames, and analyzing function behavior.

This investigation also explores the relationship between memory management and cybersecurity. Improper memory handling can introduce programming errors that may lead to unexpected behavior, crashes, or security vulnerabilities. Understanding how memory is allocated, accessed, modified, and released is therefore essential when analyzing the security of software.



## Investigation Approach

Reading source code allows us to understand the logic written by the programmer, but it does not necessarily reveal the complete runtime behavior of the program.

By using GDB, we can observe a program while it executes, inspect its internal state, follow function calls, examine memory addresses, and analyze how values change throughout execution.

This allows us to compare what the source code suggests should happen with what we can actually observe during a specific execution.

Rather than simply reading code, the goal is to investigate what is happening inside the program and understand why.

## Environment

The investigation was conducted in the following environment:

- **Operating System:** Kali Linux (Debian-based, x86_64).
- **Compiler:** GCC (GNU Compiler Collection).
- **Debugger:** GDB (GNU Debugger).
- **Programming Language:** C.

### Compilation

The program was compiled using the following command:

```bash
gcc -g -O0 -Wall -Wextra -fno-omit-frame-pointer memory_lab.c -o memory_lab
```

The compilation flags were selected to facilitate debugging and program inspection.

## Experiment 01: Pointer Address vs. Allocated Memory Address

During the investigation of `crear_datos()`, two different memory addresses were observed:

- **Pointer variable address:** `0x7fffffffdcf0` (example).
- **Allocated memory address:** `0x555555559010` (example).

The first address represents the memory location where the pointer variable `datos` is stored.

The second address represents the memory location of the dynamically allocated block in the Heap, which `datos` points to.

This experiment demonstrated that a pointer variable and the memory it references are two separate objects with different memory addresses.

## Experiment 02: Pointer Aliasing and Memory Deallocation

Two pointer variables were used to reference the same dynamically allocated memory block:

```c
int *datos = malloc(4 * sizeof(int));
int *copia = datos;
```

Both pointers stored the same memory address, although they were independent pointer variables.

When modifying the allocated memory through `datos`, the changes were also visible through `copia`, since both pointers referenced the same memory block.

The following operations were then performed:

```c
free(datos);
datos = NULL;
```

The allocated memory was released, and `datos` was explicitly assigned `NULL`.

However, assigning `NULL` to `datos` did not modify `copia`. The latter retained the previous address and became a dangling pointer.

This demonstrates that releasing dynamically allocated memory does not automatically invalidate other pointers referencing the same block.

**Security relevance:** Retaining and subsequently using pointers to deallocated memory can introduce Use-After-Free vulnerabilities, potentially leading to memory corruption or other security consequences.
