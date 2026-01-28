#ifndef FUNC_H
#define FUNC_H

#include <stddef.h>

typedef enum {
    SUCCESS = 0,
    ERROR_NULL_PTR,
    ERROR_INVALID_FORMAT,
    ERROR_INVALID_BASE,
    ERROR_BUFFER_OVERFLOW,
    ERROR_MEMORY_ALLOCATION,
    ERROR_INVALID_CHARACTER,
    ERROR_EMPTY_STRING,
    ERROR_OVERFLOW,
    ERROR_UNKNOWN_MEMORY_TYPE
} StatusCode;

StatusCode intToRoman(int num, char *buffer, size_t buffer_size);
StatusCode uintToZeckendorf(unsigned int num, char *buffer, size_t buffer_size);
StatusCode tenToBase(int num, int base, char *buffer, size_t buffer_size, int to_upper);
StatusCode baseToTen(const char *str, int base, int *result, int to_upper);
void define_size(int* size, const char type);
StatusCode memory_dump(const unsigned char* bytes, const char type, char* buffer, size_t buffer_size);

#endif