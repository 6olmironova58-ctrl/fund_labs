#include "func.h"
#include "validate.h"
#include <stdio.h>

void usage() {
    printf("<program name> <epsilon>");
}

void error(const char* message) {
    printf("Ошибка: %s\n", message);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3){
        usage();
        return 1;
    }

    double epsilon;
    if (!parseDouble(argv[1], &epsilon) || !validateE(epsilon)) {
            error("некорректное значение epsilon");
            return 1;
        }

    printf("Значения игтегралов с точность %6f\n", epsilon);
    printf("A: %6f\n", partitionSelection(IntegA, epsilon));
    printf("B: %6f\n", partitionSelection(IntegB, epsilon));
    printf("C: %6f\n", partitionSelection(IntegC, epsilon));
    printf("D: %6f\n", partitionSelection(IntegD, epsilon));

    return 0;
}