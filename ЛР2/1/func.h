#ifndef FUNC_H
#define FUNC_H

typedef enum {
    SUCCESS = 0,
    INVALID_BASE,
    INVALID_FRACTION,
    CONVERSION_ERROR
} StatusCode;

int gcd(int a, int b);
StatusCode float_to_fraction(double value, long long* numerator, long long* denominator);
StatusCode has_finite_representation(int base, int* results, int count, ...);

#endif