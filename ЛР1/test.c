#include <stdlib.h>
#include <stdio.h>

void memory_issues() {
    // Утечка памяти
    char *leak = malloc(100);
    
    // Use-after-free
    int *ptr = malloc(10 * sizeof(int));
    free(ptr);
    ptr[0] = 1;  // Ошибка!
}

int main() {
    printf("Testing Valgrind in Docker...\n");
    memory_issues();
    return 0;
}