#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include "func.h"

void usage() { 
    printf("<program name> <flag> <x>\n"); 
}

void error(const char* message) {
    fprintf(stderr, "Ошибка: %s\n", message);
}

int main(int argc, char *argv[]) {
    if (argc < 3){
        error("мало аргументов");
        usage();
        return 1;
    }

    char *endptr;
    long long x = strtoll(argv[argc - 1], &endptr, 10);

    if ((*endptr != '\0') || (x < 0)) {
        error("не корректное число");
        return 1;
    }
    
    for (int i = 1; i < argc - 1; i++) {
        if ((argv[i][0] != '-') && (argv[i][0] != '/'))
            continue;

        switch (argv[i][1]) {
            case 'h':
                printf("Флаг h: ");
                multiples(x);
                break;
            case 'p':
                printf("Флаг p: ");
                justNumber(x);
                break;
            case 's':
                printf("Флаг s: ");
                inSixteen(x);
                printf("\n");
                break;
            case 'e':
                printf("Флаг e:\n");
                printTable(x);
                break;
            case 'a':
                printf("Флаг a: ");
                summ(x);
                break;
            case 'f':
                printf("Флаг f: ");
                factorial(x);
                break;
            default:
                printf("undefined flag: %s", argv[i][1]);
                break;
        }
    }
}
