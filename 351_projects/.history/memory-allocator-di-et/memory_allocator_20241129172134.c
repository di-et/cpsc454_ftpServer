#include <assert.h>
#include <stdio.h>
#include <unistd.h> // For sbrk

#include "memory_manager.h"

int main(int argc, char *argv[])
{
    printf("------main beginning-------\n");

    // allocate 100 bytes of memory
    void *ptr1 = malloc(100);
    memory_manager_print_heap();
    
    
    // printf("ptr1 = %p\n", ptr1);
    // assert(ptr1 != NULL);
    // memory_manager_print_heap();

    // printf("------reallocating ptr1 beginning-------\n");
    // ptr1 = memory_manager_realloc(ptr1, 200);
    // memory_manager_print_heap();
    // printf("------reallocating ptr1 end-------\n");

    // memory_manager_free(ptr1);

    printf("------main end-------\n");

    return 0;
}