#include "func.h"

#include <limits.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include <stdio.h>

StatusCode intToRoman(int num, char *buffer, size_t buffer_size) {
    if (!buffer || buffer_size == 0) return ERROR_NULL_PTR;
    if (num < 1 || num > 3999) return ERROR_INVALID_FORMAT;

    const char *thousands[] = {"", "M", "MM", "MMM"};
    const char *hundreds[] = {"", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"};
    const char *tens[] = {"", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"};
    const char *ones[] = {"I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"};

    int idx = 0;
    int part = num / 1000;
    if (part > 0) {
        const char *roman = thousands[part];
        size_t len = strlen(roman);
        if (idx + len >= buffer_size) return ERROR_BUFFER_OVERFLOW;
        strcpy(buffer + idx, roman);
        idx += len;
    }

    num %= 1000;
    part = num / 100;
    if (part > 0) {
        const char *roman = hundreds[part];
        size_t len = strlen(roman);
        if (idx + len >= buffer_size) return ERROR_BUFFER_OVERFLOW;
        strcpy(buffer + idx, roman);
        idx += len;
    }

    num %= 100;
    part = num / 10;
    if (part > 0) {
        const char *roman = tens[part];
        size_t len = strlen(roman);
        if (idx + len >= buffer_size) return ERROR_BUFFER_OVERFLOW;
        strcpy(buffer + idx, roman);
        idx += len;
    }

    num %= 10;
    part = num;
    if (part > 0) {
        const char *roman = ones[part - 1];
        size_t len = strlen(roman);
        if (idx + len >= buffer_size) return ERROR_BUFFER_OVERFLOW;
        strcpy(buffer + idx, roman);
        idx += len;
    }

    buffer[idx] = '\0';
    return SUCCESS;
}

StatusCode uintToZeckendorf(unsigned int num, char *buffer, size_t buffer_size) {
    if (!buffer || buffer_size == 0) return ERROR_NULL_PTR;
    
    if (num == 0) {
        if (buffer_size < 2) return ERROR_BUFFER_OVERFLOW;
        strcpy(buffer, "0");
        return SUCCESS;
    }

    unsigned int fib[50];
    int fib_count = 0;
    fib[fib_count++] = 1;
    fib[fib_count++] = 2;
    
    while (fib[fib_count - 1] <= num && fib_count < 50) {
        fib[fib_count] = fib[fib_count - 1] + fib[fib_count - 2];
        fib_count++;
    }

    char temp[50];
    int temp_idx = 0;
    unsigned int remaining = num;
    
    int started = 0;
    for (int i = fib_count - 2; i >= 0; i--) {
        if (fib[i] <= remaining) {
            if (temp_idx + 2 >= sizeof(temp)) return ERROR_BUFFER_OVERFLOW;
            temp[temp_idx++] = '1';
            remaining -= fib[i];
            started = 1;
        } else if (started) {
            if (temp_idx + 2 >= sizeof(temp)) return ERROR_BUFFER_OVERFLOW;
            temp[temp_idx++] = '0';
        }
    }
    temp[temp_idx] = '\0';

    int idx = 0;
    for (int i = temp_idx - 1; i >= 0; i--) {
        if (idx + 2 >= buffer_size) return ERROR_BUFFER_OVERFLOW;
        buffer[idx++] = temp[i];
    }
    buffer[idx] = '\0';
    
    return SUCCESS;
}

StatusCode tenToBase(int num, int base, char *buffer, size_t buffer_size, int to_upper) {
    if (!buffer || buffer_size == 0) return ERROR_NULL_PTR;
    if (base < 2 || base > 36) base = 10;

    char tmp[65];
    int idx = 0;
    unsigned int n = (num < 0) ? -num : num;

    if (n == 0) {
        if (buffer_size < 2) return ERROR_BUFFER_OVERFLOW;
        buffer[0] = '0';
        buffer[1] = '\0';
        return SUCCESS;
    }

    do {
        int rem = n % base;
        if (rem < 10) {
            tmp[idx++] = rem + '0';
        } else {
            tmp[idx++] = to_upper ? (rem - 10 + 'A') : (rem - 10 + 'a');
        }
        n /= base;
    } while (n > 0 && idx < 64);

    if (num < 0)
        tmp[idx++] = '-';

    if (idx >= buffer_size) return ERROR_BUFFER_OVERFLOW;

    for (int i = 0; i < idx / 2; i++) {
        char temp = tmp[i];
        tmp[i] = tmp[idx - 1 - i];
        tmp[idx - 1 - i] = temp;
    }
    tmp[idx] = '\0';

    if (base > 10)
        for (int i = 0; tmp[i] != '\0'; i++)
            if (isalpha((unsigned char)tmp[i])) {
                if (to_upper && !isupper((unsigned char)tmp[i])) {
                    tmp[i] = toupper((unsigned char)tmp[i]);
                } else if (!to_upper && !islower((unsigned char)tmp[i])) {
                    tmp[i] = tolower((unsigned char)tmp[i]);
                }
            }


    strcpy(buffer, tmp);
    return SUCCESS;
}

StatusCode baseToTen(const char *str, int base, int *result, int to_upper) {
    if (!str || !result) return ERROR_NULL_PTR;
    if (base < 2 || base > 36) return ERROR_INVALID_BASE;
    if (strlen(str) == 0) return ERROR_EMPTY_STRING;

    char *endptr;
    const char *p = str;

    while (isspace((unsigned char)*p))
        p++;

    const char *check_ptr = p;
    int has_digits = 0;
    
    while (*check_ptr && !isspace((unsigned char)*check_ptr)) {
        char c = *check_ptr;
        
        if (c == '-' || c == '+') {
            if (check_ptr != p) return ERROR_INVALID_CHARACTER;
        }
        else if (c >= '0' && c <= '9') {
            if ((c - '0') >= base) return ERROR_INVALID_CHARACTER;
            has_digits = 1;
        }
        else if (isalpha((unsigned char)c)) {
            if (to_upper) {
                if (!isupper((unsigned char)c) || (c - 'A' + 10) >= base)
                    return ERROR_INVALID_CHARACTER;
            } else {
                if (!islower((unsigned char)c) || (c - 'a' + 10) >= base)
                    return ERROR_INVALID_CHARACTER;
            }
            has_digits = 1;
        }
        else return ERROR_INVALID_CHARACTER;
        
        check_ptr++;
    }

    if (!has_digits) return ERROR_EMPTY_STRING;

    long long_value = strtol(str, &endptr, base);
    
    while (isspace((unsigned char)*endptr)) endptr++;
    
    if (*endptr != '\0') return ERROR_INVALID_CHARACTER;
    
    if (long_value > INT_MAX || long_value < INT_MIN)
        return ERROR_INVALID_FORMAT;
    
    *result = (int)long_value;
    return SUCCESS;
}

void define_size(int* size, const char type) {
    switch (type) {
        case 'i': *size = sizeof(int); break;
        case 'u': *size = sizeof(unsigned int); break;
        case 'd': *size = sizeof(double); break;
        case 'f': *size = sizeof(float); break;
        default: *size = 0; break;
    }
}

StatusCode memory_dump(const unsigned char* bytes, const char type, char* buffer, size_t buffer_size) {
    if (!bytes || !buffer) return ERROR_NULL_PTR;
    
    int size = 0;
    define_size(&size, type);
    if (size == 0) return ERROR_UNKNOWN_MEMORY_TYPE;
    
    if (buffer_size < (size_t)(size * 8 + size)) return ERROR_BUFFER_OVERFLOW;
    
    int index = 0;
    
    for (int i = 0; i < size; ++i) {
        for (int j = 7; j >= 0; --j)
            buffer[index++] = (bytes[i] & (1 << j)) ? '1' : '0';
        
        if (i < size - 1) 
            buffer[index++] = ' ';
    }
    buffer[index] = '\0';
    return SUCCESS;
}