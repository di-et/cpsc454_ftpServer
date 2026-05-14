#include <assert.h>
#include <stdio.h>
#include <unistd.h> // For sbrk

#include "memory_manager.h"

int main(int argc, char *argv[])
{
    printf("Hello, World!\n");

    // memory_manager_print_heap();
    printf("-------------\n");
    void *ptr1 = malloc(100);
    memory_manager_print_heap();
    printf("-------------\n");
    // printf("ptr1 = %p\n", ptr1);
    // assert(ptr1 != NULL);
    // memory_manager_print_heap();
    // printf("-------------\n");

    // printf("reallocating ptr1\n");
    // ptr1 = memory_manager_realloc(ptr1, 200);
    // printf("-------------\n");
    // memory_manager_print_heap();
    // printf("-------------\n");

    free(ptr1);

    return 0;
}