#include "func.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

static void error(const char* message) {
    fprintf(stderr, "Ошибка: %s\n", message);
}

//h
static void printMultiples(int n) {
    if (n == -1) {
        printf("Нет чисел кратных в пределах 100\n");
        return;
    } 
    printf("%d\n", n); 
}

void multiples(long long x) {
    int f = 1;
    for(long long i = 1; i <= 100; i++) {
        if (i % x == 0) {
            f = 0;
            printMultiples(i);
        }
    }
    if (f == 1) {
        printMultiples(-1);
    }
}

//p
static void printJN(int status) {
    if (status == 2)
        printf("Не простое\n");
    else if (status == 1)
        printf("Простое\n");
    else printf("Составное\n");
}

void justNumber(long long x) {
    int f = 1;
    if (x == 1) 
        f = 2;
    if ((x % 2 == 0) && (x != 2))
        f = 0;
    for (long long i = 3; i * i <= x; i += 2) {
        if (x % i == 0)
            f = 0;
    }
    printJN(f);
}

//s
static void printSixteen(int n) {
    switch (n) {
    case 15:
        printf("F ");
        break;
    case 14:
        printf("E ");
        break;
    case 13:
        printf("D ");
        break;
    case 12:
        printf("C ");
        break;
    case 11:
        printf("B ");
        break;
    case 10:
        printf("A ");
        break; 
    default:
        printf("%d ", n);
        break;
    }
}

void inSixteen(long long x){
    if (x == 0) 
        return;
    inSixteen(x / 16);
    printSixteen(x % 16);
}

//e
static long long calculatePower(int base, int exp) {
    long long power = 1;
    for (int i = 0; i < exp; i++) {
        power *= base;
    }
    return power;
}

void printTable(long long x) {
    if (x > 10) {
        error("Слишком большое х");
        return;
    }
    
    if (x == 0) {
        printf("x = 0\n");
        return;
    }
    
    printf("     ");
    for (int exp = 1; exp <= x; exp++) {
        printf(" %8d ", exp);
    }
    printf("\n");

    for (int base = 1; base <= x; base++) {
        printf("%5d", base);
        for (int exp = 1; exp <= x; exp++) {
            printf(" %8llu ", calculatePower(base, exp));
        }
        printf("\n");
    }
}

void printAnswer(long long n) {
    if (n > 0)
        printf("%lld", n);
    printf("\n");
}

//a
void summ(long long x) {
    long long sum = 0;
    if (x >= INT_MAX){
        error("Cлишком большое х");
        printAnswer(0);
        return;
    }
    for (long long i = 1; i < x + 1; i++)
        sum +=i;
    printAnswer(sum);
}

//f
void factorial(long long x) {
    if (x > 20) {
        printAnswer(0);
        error("Cлишком большое х");
        return;
    }
    long long f = 1;
    for (int i = 1; i < x + 1; i++)
        f *=i;
    printAnswer(f);
}