#include <assert.h>
#include <stdio.h>
#include <unistd.h> // For sbrk

#include "memory_manager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(int argc, char *argv[])
{
  printf("------main beginning-------\n");

  

  

  return 0;
}

// printf("------main beginning-------\n");

// void *ptr1 = memory_manager_malloc(100); // ptr1 is declared and 100 bytes of memory is allocated.
// memory_manager_print_heap(); // print the heap

// printf("ptr1 = %p\n", ptr1); // address of the 100 bytes of allocated memory.
// assert(ptr1 != NULL); // check if ptr1 is not NULL
// memory_manager_print_heap();

// printf("------reallocating ptr1 beginning-------\n");
// ptr1 = memory_manager_realloc(ptr1, 200);

// memory_manager_print_heap();
// printf("------reallocating ptr1 end-------\n");
// memory_manager_free(ptr1);

// char* ptr2 = memory_manager_malloc(1000);
// memory_manager_print_heap();

// memory_manager_free(ptr1);
// memory_manager_print_heap();

// printf("------main end-------\n");
