#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sbrk

#include <string.h> // For memset

#include "memory_manager.h"

#define LIST_SIZE 1000
#define MIN_BLOCK_SIZE 4096

typedef struct block
{
    size_t size;
    char *address;
    int is_free;
} block_t;

block_t blocks[LIST_SIZE];

int blocks_in_use = 0;

void *malloc(size_t requested_size)
{
    // printf("memory_manager_malloc(%ld)\n", requested_size);
    // look for a block in blocks that is free and is bigger than requested size (check)
    for (int ix = 0; ix < blocks_in_use; ix++)
    {
        if (blocks[ix].is_free && blocks[ix].size >= requested_size)
        {
            block_t *huge_block = &blocks[ix];
            // if found, return the address of the block, marked its not free(check)
            size_t rest = huge_block->size - requested_size;
            // if its to big split it and put the rest as a free block(check)
            if (rest > 0)
            {
                // save the rest as a new free block
                blocks[blocks_in_use].size = rest; // size of the free block
                blocks[blocks_in_use].address = &huge_block->address[requested_size];
                blocks[blocks_in_use].is_free = 1; // is.free is free

                blocks_in_use++;

                huge_block->size = requested_size;
            }

            // printf("memory_manager_malloc: returning %p of size %ld\n", huge_block->address, huge_block->size); // address of the 100 bytes of allocated memory.
            huge_block->is_free = 0;
            memory_manager_print_heap();
            return huge_block->address;
        }
    }
    // if not found, use sbrk to get more memory and put it in a new block and return the apporpriate amount of memory
    int allocated_size = requested_size;
    if (allocated_size < MIN_BLOCK_SIZE)
    {
        allocated_size = MIN_BLOCK_SIZE;
    }
    void *allocated_memory_block = sbrk(allocated_size);
    blocks[blocks_in_use].size = requested_size;
    blocks[blocks_in_use].address = allocated_memory_block;
    blocks[blocks_in_use].is_free = 0; // is.free is in use
    blocks_in_use++;

    if (allocated_size > requested_size)
    {
        blocks[blocks_in_use].size = allocated_size - requested_size;
        // blocks[blocks_in_use].address = &allocated_memory_block[requestedSize];

        // Option 1: Simple pointer arithmetic
        blocks[blocks_in_use].address = allocated_memory_block + requested_size;
        // printf("allocated_memory_block=%p, requestedSize=%ld, blocks[blocks_in_use].address=%p\n", allocated_memory_block, requestedSize, blocks[blocks_in_use].address);

        // Option 2: Cast to char* for explicit pointer arithmetic
        // blocks[blocks_in_use].address = (void *)((char *)allocated_memory_block + requestedSize);

        blocks[blocks_in_use].is_free = 1;
        blocks_in_use++;
    }
    // printf("allocated_memory_block=%p, requestedSize=%ld, blocks[blocks_in_use].address=%p\n", allocated_memory_block, requested_size, blocks[blocks_in_use - 1].address);

    return allocated_memory_block;
}

void free(void *ptr)
{
    // find the block in the list and change it from allocated to free
    for (int ix = 0; ix < blocks_in_use; ix++)
    {
        if (blocks[ix].address == ptr)
        {
            blocks[ix].is_free = 1;
            return;
        }
    }
    printf("Error in memory_manager_free: block not found (%p) memory block\n", ptr);
    memory_manager_print_heap();
}

void *realloc(void *ptr, size_t size)
{
    // printf("memory_manager_realloc(%p, %ld)\n", ptr, size);
    // function shall deallocate the old memory block, and allocate a new memory block of size bytes
    if (ptr == NULL)
    {
        // if ptr is NULL, the function shall behave like malloc
        perror("ptr is NULL");
        return malloc(size);
    }
    if (size == 0)
    {
        // if size is 0, the function shall behave like free
        perror("size is 0");
        free(ptr);
        return NULL;
    }

    for (int ix = 0; ix < blocks_in_use; ix++)
    {
        block_t *old_block = &blocks[ix];
        if (old_block->address != ptr)
            continue;

        // printf("memory_manager_realloc: size before realloc blocks[ix].size=%ld\n", old_block->size);         // size before realloc
        // printf("memory_manager_realloc: address before realloc blocks[ix].address=%p\n", old_block->address); // address before realloc
        if (old_block->size >= size)
        {
            return ptr;
        }

        void *new_ptr = malloc(size);
        if (new_ptr == NULL)
        {
            return NULL;
        }
        memcpy(new_ptr, ptr, old_block->size);

        // printf("memory_manager_realloc: freeing %p\n", ptr);
        free(ptr);

        // printf("memory_manager_realloc: size after realloc size=%ld\n", size);         // size after realloc
        // printf("memory_manager_realloc: address after realloc new_ptr=%p\n", new_ptr); // address after realloc

        return new_ptr;
    }
    memory_manager_print_heap();

    return NULL;
}

void memory_manager_print_heap()
{
    for (int ix = 0; ix < blocks_in_use; ix++)
    {
        printf("Block %3d: size=%5ld, address=%p, is_free=%d\n", ix, blocks[ix].size, blocks[ix].address, blocks[ix].is_free);
    }
}
