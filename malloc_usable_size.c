#include <stdio.h>
#include <malloc/malloc.h>
#include <stdlib.h>


int main() {
    void *ptr = malloc(100);
    printf("Requested 100 bytes, actual allocated: %zu\n", malloc_usable_size(ptr));
    free(ptr);
    return 0;
}
