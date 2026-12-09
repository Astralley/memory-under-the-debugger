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

This section explores pointer aliasing and the consequences of releasing dynamically allocated memory while other pointers still retain references to it.

The following code modification was used to reason about the behavior of two pointers referencing the same memory block:

```c
int *datos = malloc(4 * sizeof(int));
int *copia = datos;
```

Both pointer variables store the same memory address, although they are independent variables.

Modifying the allocated memory through either pointer affects the same underlying memory block.

The following operations illustrate the memory deallocation scenario:

```c
free(datos);
datos = NULL;
```

The `free()` call releases the allocated memory. Assigning `NULL` to `datos` changes only that pointer variable; it does not modify `copia`.

As a result, `copia` retains the previous address and becomes a dangling pointer.


## GDB Investigation: Pointer Address Inspection

The investigation began by entering the `crear_datos()` function using the `step` command. The `next` command was then used to advance through the function without entering additional function calls.

After dynamically allocating memory and initializing the first element, three GDB expressions were used to examine the pointer variable `datos` from different perspectives.

**1. Pointer value**

```gdb
(gdb) print datos
$1 = (int *) 0x555555559010
```

This output shows the address stored in the pointer variable `datos`. It represents the beginning of the dynamically allocated memory block.

**2. Pointer variable address**

```gdb
(gdb) print &datos
$2 = (int **) 0x7fffffffdc30
```

The `&` operator retrieves the address of the pointer variable itself.

This demonstrates that the pointer variable and the allocated memory block occupy different memory locations.

**3. Dereferencing the pointer**

```gdb
(gdb) print *datos
$3 = 10
```

The `*` operator dereferences the pointer, allowing access to the value stored at the memory address it references.

In this execution, the first element contained `10`, as previously initialized by the function.

**Observation:**

This investigation demonstrated the distinction between a pointer's stored address, the address of the pointer variable itself, and the value accessed through dereferencing.


**Important distinction:** This section documents a conceptual analysis based on the original memory investigation. The modified aliasing scenario was not independently verified through a separate GDB execution.

**Security relevance:** Using a dangling pointer to access memory after its lifetime has ended can result in a Use-After-Free vulnerability, potentially causing memory corruption or other security consequences.

![Pointer Address Inspection](../screenshots/01-pointer-address.png)

## GDB Investigation: Stack Frame Inspection

The investigation began by setting a breakpoint at the entry point of the `crear_datos()` function.

After starting the program, GDB stopped execution when `crear_datos()` was reached. The `backtrace` command was then used to inspect the active function call stack.

**1. Inspecting the call stack**

```gdb
(gdb) backtrace
#0  crear_datos (cantidad=4) at archivo.c:5
#1  main () at archivo.c:38
```

The output shows two active stack frames:

- `crear_datos()` is the currently executing function.
- `main()` is the function that called `crear_datos()`.

Although execution is currently inside `crear_datos()`, `main()` remains active because it is waiting for the called function to return.

**2. Observing function termination**

The `finish` command was used to continue execution until `crear_datos()` returned.

```gdb
(gdb) finish
Value returned is $1 = (int *) 0x555555559010
```

GDB displayed the pointer returned by the function, representing the address of the dynamically allocated memory block.

**3. Inspecting the call stack after returning**

The `backtrace` command was executed again:

```gdb
(gdb) backtrace
#0  main () at archivo.c:38
```

This time, `crear_datos()` no longer appeared in the call stack.

Its stack frame was no longer active because the function had finished executing and returned control to `main()`.

**Observation:**

This investigation demonstrated how function calls are represented in the active call stack and how stack frames change as functions begin and finish their execution.

It also showed that a calling function remains active while waiting for the called function to return.

![Stack Frame Inspection](../screenshots/02-stack-frames.png)

## GDB Investigation: Memory Inspection

The purpose of this investigation was to examine the same dynamically allocated memory region using different GDB formats and unit sizes.

The pointer `valores` was used as the starting address for each memory inspection command.

**1. Inspecting integer values in hexadecimal**

```gdb
(gdb) x/4xw valores
0x555555559010: 0x0000000a  0x00000014  0x0000001e  0x00000028
```

This command examines four units of four bytes each, displaying their contents in hexadecimal.

Since each integer occupies four bytes in this environment, the output represents the four initialized integers: 10, 20, 30, and 40.

**2. Comparing signed and unsigned decimal representations**

```gdb
(gdb) x/4dw valores
0x555555559010: 10  20  30  40

(gdb) x/4uw valores
0x555555559010: 10  20  30  40
```

These commands examine the same four units but display their contents in decimal format.

The `d` format represents values as signed decimal integers, while `u` represents them as unsigned decimal integers.

In this particular execution, both formats displayed the same values.

**3. Inspecting memory byte by byte**

```gdb
(gdb) x/16xb valores
0x555555559010: 0x0a  0x00  0x00  0x00  0x14  0x00  0x00  0x00
0x555555559018: 0x1e  0x00  0x00  0x00  0x28  0x00  0x00  0x00
```

This command examines sixteen individual bytes and displays each one in hexadecimal.

The output reveals how the four integers are represented in memory, with each integer occupying four consecutive bytes.

The byte ordering observed in this environment follows the little-endian format, where the least significant byte is stored at the lowest memory address.

**4. Changing the inspection unit size**

The following command examines four units of two bytes each:

```gdb
(gdb) x/4xh valores
0x555555559010: 0x000a  0x0000  0x0014  0x0000
```

Unlike the previous inspection, the output no longer displays complete four-byte integers. Instead, each integer is divided into two-byte units.

Finally, the following command examines two units of eight bytes each:

```gdb
(gdb) x/2xg valores
0x555555559010: 0x000000140000000a  0x000000280000001e
```

Each unit now contains eight bytes, grouping the contents of two consecutive integers together.

**Observation:**

This investigation demonstrated that the same memory region can be examined using different formats and unit sizes without modifying its contents.

By changing the inspection parameters, it became possible to observe the representation of integer values, examine individual bytes, and understand how multiple bytes are grouped into larger units.

This provided a clearer understanding of how dynamically allocated data is represented and organized in memory.

![Memory Inspection](../screenshots/03-memory-inspection.png)
