#include "func.h"
#include <string.h>
#include <stdio.h>

char valueToChar(int value) {
    if (value >= 0 && value <= 9) {
        return '0' + value;
    } else if (value >= 10 && value <= 35) {
        return 'a' + (value - 10);
    }
    return '?';
}

void intToString(long long num, int base, char* result) {
    char buffer[100];
    int i = 0;
    int isNegative = 0;
    
    if (num < 0) {
        isNegative = 1;
        num = -num;
    }

    if (num == 0) {
        result[0] = '0';
        result[1] = '\0';
        return;
    }

    while (num > 0) {
        int digit = num % base;
        buffer[i++] = valueToChar(digit);
        num /= base;
    }

    int j = 0;
    if (isNegative) {
        result[j++] = '-';
    }

    while (i > 0) {
        result[j++] = buffer[--i];
    }
    result[j] = '\0';
}

void removeZeros(char* str) {
    int len = strlen(str);
    int start = 0;
    int isNegative = 0;

    if (len > 0 && str[0] == '-') {
        isNegative = 1;
        start = 1;
    }

    while (start < len - 1 && str[start] == '0') {
        start++;
    }

    if (start > (isNegative ? 1 : 0)) {
        if (isNegative) {
            memmove(str + 1, str + start, len - start + 1);
            str[0] = '-';
        } else {
            memmove(str, str + start, len - start + 1);
        }
    }
    
    if ((len == 1 && str[0] == '0') || (len == 2 && str[0] == '-' && str[1] == '0')) {
        str[0] = '0';
        str[1] = '\0';
    }
}