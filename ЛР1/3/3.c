#include "func.h"
#include "validate.h"
#include <stdio.h>
#include <string.h>

void usage() {
    printf("<program name> <flag q> <epsilon> <a> <b> <c> - решение квадратного уравнения\n");
    printf("<program name> <flag m> <a> <b> - проверка кратности\n");
    printf("<program name> <flag t> <epsilon> <a> <b> <c> - проверка прямоугольного треугольника\n");
}

void error(const char* message) {
    fprintf(stderr, "Ошибка: %s\n", message);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        usage();
        return 1;
    }

    const char* f = argv[1];
    
    if (!validateFlag(f) || !validateArgc(argc, f)) {
        usage();
        return 1;
    }

    if (strcmp(f, "-q") == 0 || strcmp(f, "/q") == 0) {
        double epsilon, a, b, c;
        
        if (!parseDouble(argv[2], &epsilon) || !validateE(epsilon)) {
            error("некорректное значение epsilon");
            return 1;
        }
        
        if (!parseDouble(argv[3], &a) || !parseDouble(argv[4], &b) || 
            !parseDouble(argv[5], &c)) {
            error("некорректные коэффициенты уравнения");
            return 1;
        }
        
        solveQuadraticPermutations(epsilon, a, b, c);
        
    } else if (strcmp(f, "-m") == 0 || strcmp(f, "/m") == 0) {
        int a, b;
        
        if (!parseInt(argv[2], &a) || !parseInt(argv[3], &b)) {
            error("некорректные целые числа");
            return 1;
        }
        
        if (!validateNoZero(a) || !validateNoZero(b)) {
            error("числа должны быть ненулевыми");
            return 1;
        }
        
        if (checkMultiple(a, b)) {
            printf("%d кратно %d\n", a, b);
        } else {
            printf("%d не кратно %d\n", a, b);
        }
        
    } else if (strcmp(f, "-t") == 0 || strcmp(f, "/t") == 0) {
        double epsilon, a, b, c;
        
        if (!parseDouble(argv[2], &epsilon) || !validateE(epsilon)) {
            error("некорректное значение epsilon");
            return 1;
        }
        
        if (!parseDouble(argv[3], &a) || !parseDouble(argv[4], &b) || 
            !parseDouble(argv[5], &c)) {
            error("некорректные длины сторон");
            return 1;
        }
        
        if (!validateTriangleSides(a, b, c)) {
            error("некорректные длины сторон треугольника");
            return 1;
        }
        
        if (checkRightTriangle(epsilon, a, b, c)) {
            printf("Треугольник является прямоугольным\n");
        } else {
            printf("Треугольник не является прямоугольным\n");
        }
        
    } else {
        error("неизвестный флаг");
        usage();
        return 1;
    }

    return 0;
}