#include "validate.h"
#include "validate.h"
#include <stdlib.h>

int parseDouble(const char* str, double* result) {
    char* endptr;
    *result = strtod(str, &endptr);
    if (endptr != str && *endptr == '\0')
        return 1;
    else
        return 0;
}

int validateE(double epsilon) {
    return epsilon > 0 && epsilon < 1.0;
}