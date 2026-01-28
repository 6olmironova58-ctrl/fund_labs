#include "func.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char input[100];
    long long maxAbsValue = 0;
    char maxNumber[100] = "";
    long long Value = 0;
    
    printf("Введите основание системы счисления: ");

    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Ошибка: не получилось считать систему счисления\n");
    }
        
    input[strcspn(input, "\n")] = '\0';

    char *endptr;
    long long base = strtoll(input, &endptr, base);
        
    if ((*endptr != '\0') || base < 2 || base > 36) {
        printf("Ошибка: неверная система счисления\n");
        return 0;
    }
    
    printf("Введите числа (окончание ввода: 'Stop'):\n");
    
    while (1) {
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "Stop") == 0) {
            break;
        }
        
        if (strlen(input) == 0) {
            continue;
        }

        char *endptr;
        long long number = strtoll(input, &endptr, base);
        
        if (*endptr != '\0') {
            printf("Ошибка: в '%s' обнаружены недопустимые символы\n", input);
            continue;
        }

        long long absNumber = llabs(number);
        
        if (absNumber >= maxAbsValue) {
            maxAbsValue = absNumber;
            Value = number;
            strcpy(maxNumber, input);
        }
    }
    
    if (strlen(maxNumber) == 0) {
        printf("Не было введено ни одного числа\n");
        return 0;
    }

    removeZeros(maxNumber);

    printf("\nМаксимальное по модулю число: %s\n", maxNumber);
    printf("Его представление в различных системах счисления:\n");
    
    int bases[] = {9, 18, 27, 36};
    char result[100];
    
    for (int i = 0; i < 4; i++) {
        intToString(llabs(Value), bases[i], result);
        removeZeros(result);
        
        if (Value < 0) {
            char temp[100];
            temp[0] = '-';
            strcpy(temp + 1, result);
            strcpy(result, temp);
        }
        
        printf("%2d: %s\n", bases[i], result);
    }
    return 0;
}