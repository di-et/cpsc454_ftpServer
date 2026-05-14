#include <assert.h>
#include <stdio.h>
#include <unistd.h> // For sbrk

#include "memory_manager.h"

int main(int argc, char *argv[])
{
    printf("------main beginning-------\n");

    void *ptr1 = malloc(100); // ptr1 is declared and 100 bytes of memory is allocated.
    memory_manager_print_heap(); // print the heap
    
    printf("ptr1 = %p\n", ptr1); // address of the 100 bytes of allocated memory.
    assert(ptr1 != NULL); // check if ptr1 is not NULL
    memory_manager_print_heap();

    printf("------reallocating ptr1 beginning-------\n");
    ptr1 = realloc(ptr1, 200);

    memory_manager_print_heap();
    printf("------reallocating ptr1 end-------\n");
    free(ptr1);

    char* ptr2 = malloc(1000);
    memory_manager_print_heap();

    free(ptr1);
    memory_manager_print_heap();

    printf("------main end-------\n");

    return 0;
}