#include "func.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void error(const char* message) {
    printf("Ошибка: %s\n", message);
}

int validate(int n) {
    return n > 0;
}

char* readStr() {
    char str[256];
    char* result = NULL;
    
    if (fgets(str, sizeof(str), stdin) != NULL) {
        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
            len--;
        }
        
        result = (char*)malloc(len + 1);
        if (result != NULL)
            strcpy(result, str);
    }
    
    return result;
}

int main(int argc, char* argv[]) {
    if (argc > 1){
        error("лишние аргументы при вызове функции");
        return 1;
    }

    printf("Введите количество простых чисел\n");    
    char *endptr;
    long T = strtol(readStr(), &endptr, 10);

    if ((*endptr != '\0') || !validate(T)) {
        error("не корректное число");
        return 1;
    }

    long* numbers = (long*)malloc(T * sizeof(long));
    if (numbers == NULL) {
        error("не выделена память");
        return 1;
    }

    printf("Введите порядковые номера простых чисел\n");
    for (long i = 0; i < T; i++){
        char *endptr;
        numbers[i] = strtol(readStr(), &endptr, 10);
        if ((*endptr != '\0') || !validate(numbers[i])) {
            error("некорректный ввод"); 
            free(numbers);
        return 1;
        }
    }

    for (long i = 0; i < T; i++){
        long findNum = findPrime(numbers[i]);
        printf("%ld простое число: %ld\n", numbers[i], findNum);
    }

    free(numbers);
    return 0;
}