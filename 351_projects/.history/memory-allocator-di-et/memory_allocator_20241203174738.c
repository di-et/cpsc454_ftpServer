#include <assert.h>
#include <stdio.h>
#include <unistd.h> // For sbrk

#include "memory_manager.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 
// define "x" for system malloc, include for our versions. Don't do both.
#ifdef SYSTEM_MALLOC
#define memory_manger_free free
#define memory_manger_malloc malloc
#else
#include "memory_manager.h"
#endif

int rand_between(int min, int max) { return rand() % (max - min + 1) + min; }

#define TEST_SIZE 30

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int main(int argc, char *argv[])
{
    printf("------main beginning-------\n");

  srand(time(NULL));

  char *test_string = "Now is the time for all good people to come to the aid "
                      "of their country.";

  if (argc > 1)
  {
    test_string = argv[1];
  }

  char *ptrs[TEST_SIZE];

  for (int ix = 0; ix < TEST_SIZE; ix++)
  {
    int size = rand_between(1, strlen(test_string) + 1);
    fprintf(stderr, "\n\n\n[%d] size: %d\n", ix, size);

    ptrs[ix] = memory_manager_malloc(size);
    if (ptrs[ix] == NULL)
    {
      printf("[%d] malloc failed\n", ix);
      exit(1);
    }

    int len_to_copy = MIN(strlen(test_string), size - 1);

    // fprintf(stderr, "[%d] ptrs[%d]: %p, going to copy %d chars\n", ix, ix,
    //         ptrs[ix], len_to_copy);

    strncpy(ptrs[ix], test_string, len_to_copy);
    ptrs[ix][len_to_copy] = '\0';

    fprintf(stderr, "[%x] '%s'\n", ix, ptrs[ix]);

    int index_to_free = rand_between(0, ix);
    if (ptrs[index_to_free])
    {
      fprintf(stderr, "\n[%d] randomly freeing %p ('%s')\n", index_to_free,
              ptrs[index_to_free], ptrs[index_to_free]);
      memory_manager_free(ptrs[index_to_free]);
      fprintf(stderr, "[%d] freed %p\n", index_to_free, ptrs[index_to_free]);
      ptrs[index_to_free] = NULL;
    }
  }

  for (int ix = 0; ix < TEST_SIZE; ix++)
  {
    if (ptrs[ix])
    {
      fprintf(stderr, "[%d] freeing %p (%s)\n", ix, ptrs[ix], ptrs[ix]);
      memory_manager_free(ptrs[ix]);
      fprintf(stderr, "[%d] freed %p\n", ix, ptrs[ix]);
    }
    else
    {
      fprintf(stderr, "[%d] already freed\n", ix);
    }
  }
  printf("------main end-------\n");
  return 0;
}





// int main(int argc, char *argv[])
// {
//     printf("------main beginning-------\n");

//     void *ptr1 = memory_manager_malloc(100); // ptr1 is declared and 100 bytes of memory is allocated.
//     memory_manager_print_heap(); // print the heap
    
//     printf("ptr1 = %p\n", ptr1); // address of the 100 bytes of allocated memory.
//     assert(ptr1 != NULL); // check if ptr1 is not NULL
//     memory_manager_print_heap();

//     printf("------reallocating ptr1 beginning-------\n");
//     ptr1 = memory_manager_realloc(ptr1, 200);

//     memory_manager_print_heap();
//     printf("------reallocating ptr1 end-------\n");
//     memory_manager_free(ptr1);

//     char* ptr2 = memory_manager_malloc(1000);
//     memory_manager_print_heap();

//     memory_manager_free(ptr1);
//     memory_manager_print_heap();

//     printf("------main end-------\n");

//     return 0;
// }