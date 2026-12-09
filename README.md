# Memory Under the Debugger

Investigating memory management, pointers, stack frames and program execution in C using GDB.

## About

This project explores how C programs behave during execution by investigating memory management, pointer operations, function calls and memory representation.

Using GDB (GNU Debugger), the goal is to observe program behavior, inspect memory addresses and values, examine stack frames, and understand how different operations affect program execution.

Rather than relying exclusively on source code, this project focuses on practical experiments and runtime observations.

## Objectives

- Understand how pointers interact with dynamically allocated memory.
- Investigate the relationship between stack frames and function calls.
- Examine memory contents using different GDB formats and unit sizes.
- Understand memory allocation, modification and deallocation.
- Develop practical debugging and investigation skills.

## Environment

- **Operating System:** Kali Linux (Debian-based, x86_64).
- **Programming Language:** C.
- **Compiler:** GCC.
- **Debugger:** GDB.

## Compilation

The program can be compiled using:

```bash
gcc -g -O0 -Wall -Wextra -fno-omit-frame-pointer src/memory_lab.c -o memory_lab
```

To execute it with GDB:

```bash
gdb ./memory_lab
```

## Project Structure

```text
memory-under-the-debugger/
├── README.md
├── .gitignore
├── src/
│   └── memory_lab.c
├── investigations/
│   └── 01-memory-lifecycle.md
└── screenshots/
    ├── 01-pointer-address.png
    ├── 02-stack-frames.png
    └── 03-memory-inspection.png
```

## Investigations

### 01 - Memory Lifecycle

Practical investigations using GDB to explore:

- Pointer addresses versus allocated memory addresses.
- Pointer aliasing and memory deallocation.
- Stack frame inspection and function returns.
- Memory inspection using different formats and unit sizes.

Screenshots and observations are included in the investigation documentation.

## Learning Approach

This repository documents practical experiments, observations and technical analysis while developing a deeper understanding of how programs interact with memory during execution.
