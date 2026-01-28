#include "func.h"
#include <stdio.h>

void demonstrate_finite_representation_check() {   
    int results[6];
    
    // Тест 1: Основание 10
    printf("Тест 1: Основание 10\n");
    StatusCode status = has_finite_representation(255, results, 3, 1.0/255, 0.25, 0.00000000001);
    if (status == SUCCESS) {
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.5, 10, results[0] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.25, 10, results[1] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.3333333333333333, 10, results[2] ? "конечная" : "бесконечная");
    } else {
        printf("Ошибка: %d\n", status);
    }
    printf("\n");
    
    // Тест 2: Основание 2
    printf("Тест 2: Основание 2\n");
    status = has_finite_representation(2, results, 4, 0.5, 0.25, 0.125, 0.1);
    if (status == SUCCESS) {
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.5, 2, results[0] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.25, 2, results[1] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.125, 2, results[2] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.1, 2, results[3] ? "конечная" : "бесконечная");
    } else {
        printf("Ошибка: %d\n", status);
    }
    printf("\n");
    
    // Тест 3: Основание 3
    printf("Тест 3: Основание 3\n");
    status = has_finite_representation(3, results, 3, 1.0/3, 2.0/3, 0.5);
    if (status == SUCCESS) {
        printf("Дробь %.15f в системе счисления %d: %s\n", 1.0/3, 3, results[0] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 2.0/3.0, 3, results[1] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.5, 3, results[2] ? "конечная" : "бесконечная");
    } else {
        printf("Ошибка: %d\n", status);
    }
    printf("\n");
    
    // Тест 4: Основание 16
    printf("Тест 4: Основание 16\n");
    status = has_finite_representation(16, results, 3, 0.5, 0.25, 0.1);
    if (status == SUCCESS) {
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.5, 16, results[0] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.25, 16, results[1] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.1, 16, results[2] ? "конечная" : "бесконечная");
    } else {
        printf("Ошибка: %d\n", status);
    }
    printf("\n");
    
    // Тест 5: Основание 8
    printf("Тест 5: Основание 8\n");
    status = has_finite_representation(8, results, 2, 0.125, 0.1);
    if (status == SUCCESS) {
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.125, 8, results[0] ? "конечная" : "бесконечная");
        printf("Дробь %.15f в системе счисления %d: %s\n", 0.1, 8, results[1] ? "конечная" : "бесконечная");
    } else {
        printf("Ошибка: %d\n", status);
    }
    printf("\n");
    
    // Тест 6: Некорректные параметры
    printf("Тест 6: Некорректные параметры\n");
    status = has_finite_representation(1, results, 1, 0.5); 
    printf("Основание 1: статус %d (ожидается %d)\n", status, INVALID_BASE);
    
    status = has_finite_representation(10, results, 1, 1.5);
    if (status == SUCCESS) {
        printf("Дробь 1.5: результат %s (ожидается false)\n", results[0] ? "true" : "false");
    } else {
        printf("Ошибка при обработке дроби 1.5: %d\n", status);
    }
}

int main() {
    demonstrate_finite_representation_check();
    return 0;
}