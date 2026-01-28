#include "validate.h"
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

bool validateArgc(int argc, const char* flag) {
    if (strcmp(flag, "-q") == 0 || strcmp(flag, "/q") == 0) {
        return argc == 6;
    } else if (strcmp(flag, "-m") == 0 || strcmp(flag, "/m") == 0) {
        return argc == 4;
    } else if (strcmp(flag, "-t") == 0 || strcmp(flag, "/t") == 0) {
        return argc == 6;
    }
    return false;
}

bool validateFlag(const char* flag) {
    if (flag == NULL) 
        return false;
    return (flag[0] == '-' || flag[0] == '/') && flag[1] != '\0';
}

bool validateNumber(const char* str, bool isFloat) {
    if (str == NULL || *str == '\0') return false;
    
    char* endptr;
    if (isFloat) {
        strtod(str, &endptr);
    } else {
        strtol(str, &endptr, 10);
    }
    
    return endptr != str && *endptr == '\0';
}

bool validateE(double epsilon) {
    return epsilon > 0 && epsilon < 1.0;
}

bool validateNoZero(int num) {
    return num != 0;
}

bool validateTriangleSides(double a, double b, double c) {
    if (a <= 0 || b <= 0 || c <= 0) 
        return false;
    return (a + b > c) && (a + c > b) && (b + c > a);
}

bool parseDouble(const char* str, double* result) {
    char* endptr;
    *result = strtod(str, &endptr);
    if (endptr != str && *endptr == '\0')
        return true;
    else
        return false;
}

bool parseInt(const char* str, int* result) {
    char* endptr;
    long val = strtol(str, &endptr, 10);
    
    if (endptr == str || *endptr != '\0')
        return false;
    if (val < INT_MIN || val > INT_MAX)
        return false;
    
    *result = (int)val;
    return true;
}