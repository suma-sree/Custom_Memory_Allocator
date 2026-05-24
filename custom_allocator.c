#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h> 
#include <ctype.h>
#include <stdlib.h>

#define HEAP_SIZE 10240
#define MAX_POINTERS 100

// allocation strategies
#define FIRST_FIT 1
#define BEST_FIT  2
#define WORST_FIT 3

// align to 8 bytes
#define ALIGN8(x) (((x) + 7) & ~7)

int current_strategy = FIRST_FIT;

/* ---------------- Block header ---------------- */

typedef struct block_header {
    size_t size;                 // usable size
    int free;                    // 1 = free, 0 = allocated
    struct block_header *next;   // next block in list
} block_header;

/* ---------------- Heap variables ---------------- */

static char heap[HEAP_SIZE];
static block_header *free_list = NULL;

/* ---------------- Helper functions ---------------- */

void initialize_heap() {
    free_list = (block_header*)heap;
    free_list->size = HEAP_SIZE - sizeof(block_header);
    free_list->free = 1;
    free_list->next = NULL;
}

int is_pointer_in_heap(void *ptr) {
    return (ptr >= (void*)heap) && (ptr < (void*)(heap + HEAP_SIZE));
}

block_header* get_header(void *ptr) {
    return (block_header*)((char*)ptr - sizeof(block_header));
}

/* ---------------- Strategy finders ---------------- */

block_header* find_first_fit(size_t size) {
    block_header *curr = free_list;
    while (curr) {
        if (curr->free && curr->size >= size)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

block_header* find_best_fit(size_t size) {
    block_header *curr = free_list;
    block_header *best = NULL;

    while (curr) {
        if (curr->free && curr->size >= size) {
            if (!best || curr->size < best->size)
                best = curr;
        }
        curr = curr->next;
    }
    return best;
}

block_header* find_worst_fit(size_t size) {
    block_header *curr = free_list;
    block_header *worst = NULL;

    while (curr) {
        if (curr->free && curr->size >= size) {
            if (!worst || curr->size > worst->size)
                worst = curr;
        }
        curr = curr->next;
    }
    return worst;
}

block_header* choose_block(size_t size) {
    if (current_strategy == FIRST_FIT) return find_first_fit(size);
    if (current_strategy == BEST_FIT)  return find_best_fit(size);
    return find_worst_fit(size);
}

/* ---------------- Block operations ---------------- */

int can_split(block_header *block, size_t size) {
    return block->size >= size + sizeof(block_header) + 8;
}

void split_block(block_header *block, size_t size) {
    block_header *new_block =
        (block_header*)((char*)block + sizeof(block_header) + size);

    new_block->size = block->size - size - sizeof(block_header);
    new_block->free = 1;
    new_block->next = block->next;

    block->size = size;
    block->free = 0;
    block->next = new_block;
}

void coalesce_free_blocks() {
    block_header *curr = free_list;

    while (curr && curr->next) {
        if (curr->free && curr->next->free) {
            curr->size += sizeof(block_header) + curr->next->size;
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }
}

/* ---------------- Our malloc ---------------- */

void* my_malloc(size_t size) {

    if (size == 0)
        return NULL;

    size = ALIGN8(size);

    if (!free_list)
        initialize_heap();

    block_header *block = choose_block(size);

    if (!block) {
        printf("[X] Out of memory\n");
        return NULL;
    }

    if (can_split(block, size))
        split_block(block, size);
    else
        block->free = 0;

    return (void*)((char*)block + sizeof(block_header));
}

/* ---------------- Our free ---------------- */

void my_free(void *ptr) {

    if (!ptr)
        return;

    if (!is_pointer_in_heap(ptr)) {
        printf("[X] Error: pointer not allocated by this allocator\n");
        return;
    }

    block_header *block = get_header(ptr);

    if (block->free) {
        printf("[X] Error: double free detected\n");
        return;
    }

    block->free = 1;
    coalesce_free_blocks();
}

/* ---------------- Our calloc ---------------- */

void* my_calloc(size_t n, size_t size) {

    if (n == 0 || size == 0)
        return NULL;

    if (n > SIZE_MAX / size) {
        printf("[X] calloc overflow\n");
        return NULL;
    }

    size_t total = n * size;
    void *ptr = my_malloc(total);

    if (!ptr)
        return NULL;

    memset(ptr, 0, total);
    return ptr;
}

/* ---------------- Our realloc ---------------- */

void* my_realloc(void *ptr, size_t new_size) {

    if (!ptr)
        return my_malloc(new_size);

    if (new_size == 0) {
        my_free(ptr);
        return NULL;
    }

    if (!is_pointer_in_heap(ptr)) {
        printf("[X] Error: invalid realloc pointer\n");
        return NULL;
    }

    block_header *block = get_header(ptr);

    if (block->size >= new_size)
        return ptr;

    void *new_ptr = my_malloc(new_size);

    if (!new_ptr)
        return NULL;

    memcpy(new_ptr, ptr, block->size);
    my_free(ptr);

    return new_ptr;
}

/* ---------------- Debug printing ---------------- */

void print_heap() {
    block_header *curr = free_list;

    printf("\n========= HEAP MAP =========\n");

    while (curr) {
        printf("Block %p | size %-5zu | %s\n",
            (void*)curr,
            curr->size,
            curr->free ? "FREE" : "USED");

        curr = curr->next;
    }

    printf("============================\n");
}

/* ---------------- Pointer table ---------------- */

void *pointer_table[MAX_POINTERS] = {0};

void print_pointer_table() {
    printf("\nActive pointers:\n");
    for (int i = 0; i < MAX_POINTERS; i++) {
        if (pointer_table[i])
            printf(" P%d -> %p\n", i, pointer_table[i]);
    }
}
/* ------ small helper function -------- */

int any_allocated_pointers() {
    for (int i = 0; i < MAX_POINTERS; i++) {
        if (pointer_table[i] != NULL)
            return 1;
    }
    return 0;
}


void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* ---------------- Menu program ---------------- */

int main() {

    int choice;

    while (1) {

        printf("\nCurrent strategy: %s\n",
            current_strategy == FIRST_FIT ? "First Fit" :
            current_strategy == BEST_FIT  ? "Best Fit" :
                                            "Worst Fit");

        printf("\nMenu\n");
        printf("1) malloc\n");
        printf("2) calloc\n");
        printf("3) realloc\n");
        printf("4) free\n");
        printf("5) show heap\n");
        printf("6) show pointers\n");
        printf("7) change strategy\n");
        printf("8) exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("[X] Invalid input\n");
            clear_input();
            continue;
        }
        /* ---------- malloc ---------- */

        if (choice == 1) {
            size_t size;
            printf("Size? ");
            if (scanf("%zu", &size) != 1) {
                printf("[X] Invalid size input\n");
                clear_input();
                continue;
            }
            
            for (int i = 0; i < MAX_POINTERS; i++) {
                if (!pointer_table[i]) {
                    pointer_table[i] = my_malloc(size);
                    printf("Allocated pointer P%d = %p\n", i, pointer_table[i]);
                    break;
                }
            }
        }

        /* ---------- calloc ---------- */

        else if (choice == 2) {
            size_t n, size;
            printf("Enter n and element size: ");
            if (scanf("%zu %zu", &n, &size) != 2) {
                printf("[X] Invalid input (expected two numbers)\n");
                clear_input();
                continue;
            }

            for (int i = 0; i < MAX_POINTERS; i++) {
                if (!pointer_table[i]) {
                    pointer_table[i] = my_calloc(n, size);
                    printf("Allocated (calloc) P%d = %p\n", i, pointer_table[i]);
                    break;
                }
            }
        }

        /* ---------- realloc ---------- */
        else if (choice == 3) {
            int id;
            size_t new_size;

            print_pointer_table();

            char buffer[16];
            printf("Select id (you may type P0, 0, P3, etc): ");
            scanf("%15s", buffer);
            clear_input();

            if (buffer[0] == 'P' || buffer[0] == 'p')
                id = atoi(buffer + 1);
            else
                id = atoi(buffer);

            if (id < 0 || id >= MAX_POINTERS || !pointer_table[id]) {
                printf("[X] Invalid pointer id\n");
                continue;
            }

            printf("New size? ");
            if (scanf("%zu", &new_size) != 1) {
                printf("[X] Invalid size input\n");
                clear_input();
                continue;
            }

            pointer_table[id] = my_realloc(pointer_table[id], new_size);
            printf("Reallocated P%d = %p\n", id, pointer_table[id]);
        }

        /* ---------- free ---------- */
        
        else if (choice == 4) {

            if (!any_allocated_pointers()) {
                printf("\n[!] No memory allocated yet. Nothing to free.\n");
                continue;
            }

            print_pointer_table();

            char buffer[16];
            int id;

            printf("Select id to free (you may type P0, 0, P3, etc): ");
            scanf("%15s", buffer);
            clear_input();

            if (buffer[0] == 'P' || buffer[0] == 'p')
                id = atoi(buffer + 1);
            else
                id = atoi(buffer);

            if (id < 0 || id >= MAX_POINTERS || !pointer_table[id]) {
                printf("[X] Invalid pointer id\n");
                continue;
            }


            my_free(pointer_table[id]);
            pointer_table[id] = NULL;

            printf("Freed P%d\n", id);
        }

        /* ---------- display ---------- */

        else if (choice == 5)
            print_heap();

        else if (choice == 6)
            print_pointer_table();

        /* ---------- strategy ---------- */

        else if (choice == 7) {
            printf("Choose:\n1 First Fit\n2 Best Fit\n3 Worst Fit\n> ");
            scanf("%d", &current_strategy);
        }

        else if (choice == 8)
            break;

        else
            printf("[X] Invalid option\n");
    }

    return 0;
}
