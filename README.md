# Custom Memory Allocator in C

A simple custom memory allocator implementation in C that supports `malloc`, `calloc`, `realloc`, and `free` operations using a linked-list based heap manager.

This project was built to understand how dynamic memory allocation works internally, including heap management, fragmentation handling, block splitting, and free block coalescing.

---

## Features

* Custom implementations of:

  * `my_malloc()`
  * `my_calloc()`
  * `my_realloc()`
  * `my_free()`

* Multiple allocation strategies:

  * First Fit
  * Best Fit
  * Worst Fit

* Heap visualization

* Block splitting

* Free block coalescing

* 8-byte memory alignment

* Double free detection

* Invalid pointer validation

* Interactive menu-driven testing interface

---

## Why This Project?

Memory allocators are an important part of operating systems, embedded systems, and runtime libraries.

This project was created to better understand:

* Heap memory management
* Fragmentation handling
* Allocation strategies
* Low-level systems programming concepts
* Internal working of dynamic memory allocation

---

## Project Structure

```text
.
├── custom_allocator.c
├── README.md
└── Makefile
```

---

## Building the Project

### Compile using GCC

```bash
gcc -Wall -Wextra -g -o allocator custom_allocator.c
```

### Using Makefile

```bash
make
```

---

## Running the Program

```bash
./allocator
```
```bash
make run
```

---

## Menu Interface

```text
Current strategy: First Fit

Menu
1) malloc
2) calloc
3) realloc
4) free
5) show heap
6) show pointers
7) change strategy
8) exit
```

---

## Sample Heap Output

```text
========= HEAP MAP =========
Block 004081C0 | size 8     | USED
Block 004081D4 | size 8     | USED
Block 004081E8 | size 10188 | FREE
============================
```

---

## Allocation Strategies

### First Fit

Allocates the first free block large enough for the request.

### Best Fit

Allocates the smallest suitable free block to reduce fragmentation.

### Worst Fit

Allocates from the largest available free block.

---

## Memory Management Techniques Used

### 8-byte Alignment

All allocations are aligned to 8 bytes for better memory access efficiency.

```c
#define ALIGN8(x) (((x) + 7) & ~7)
```

### Block Splitting

Large free blocks are split when possible to avoid wasting memory.

### Free Block Coalescing

Adjacent free blocks are merged to reduce heap fragmentation.

---

## Block Header Structure

```c
typedef struct block_header {
    size_t size;
    int free;
    struct block_header *next;
} block_header;
```

---

## Safety Checks

The allocator includes:

* Double free detection
* Heap boundary checking
* Invalid pointer validation
* Overflow detection in `calloc`
* Input validation for menu operations

---

## Limitations

* Fixed heap size (`10240 bytes`)
* Single-threaded implementation
* Linked-list traversal for block searching
* Maximum 100 tracked pointers in interactive mode

---

## Future Improvements

Possible enhancements:

* Dynamic heap expansion
* Memory usage statistics
* Fragmentation analysis
* Thread-safe allocator
* Performance benchmarking

---

## Concepts Practiced

* Dynamic memory allocation
* Heap management
* Linked lists
* Pointer arithmetic
* Memory fragmentation
* Systems programming in C
* Low-level debugging

---

## Compilation Requirements

* GCC / MinGW
* C99 or later

Required headers:

* stdio.h
* stdlib.h
* string.h
* stdint.h
* ctype.h

---

## Learning Outcome

This project helped in understanding how memory allocators internally manage:

* allocation
* deallocation
* fragmentation
* memory reuse
* heap organization

It also provided hands-on practice with low-level C programming and debugging.

---

## License

This project is intended for educational purposes.

## Author
GitHub: https://github.com/suma-sree