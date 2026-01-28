#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "func.h"

int gcd(int a, int b) {
    a = abs(a);
    b = abs(b);
    
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

StatusCode float_to_fraction(double value, long long* numerator, long long* denominator) {
    if (value <= 0.0 || value >= 1.0)
        return INVALID_FRACTION;
    
    double x = value;
    long long a, b, c, d;
    a = 0; b = 1;
    c = 1; d = 0;
    
    const int max_iterations = 20;
    const double epsilon = 1e-15;
    
    for (int i = 0; i < max_iterations; i++) {
        if (fabs(x) < epsilon) break;
        
        double int_part = floor(x);
        long long ip = (long long)int_part;
        
        long long a_new = ip * a + c;
        long long b_new = ip * b + d;
        
        if (a_new > 1000000000LL || b_new > 1000000000LL)
            break;
        
        c = a;
        d = b;
        a = a_new;
        b = b_new;
        
        double remainder = x - int_part;
        if (fabs(remainder) < epsilon) break;
        
        x = 1.0 / remainder;
        if (x > 1e12) break;
    }
    
    *numerator = b;
    *denominator = a;
    
    if (b > 0) {
        int divisor = gcd((int)a, (int)b);
        if (divisor > 1) {
            *numerator = a / divisor;
            *denominator = b / divisor;
        }
    }
    
    return SUCCESS;
}

static void factorize_number(int n, int* factors, int* factor_count) {
    *factor_count = 0;
    int temp = n;
    
    while (temp % 2 == 0) {
        factors[(*factor_count)++] = 2;
        temp /= 2;
    }
    
    for (int i = 3; i * i <= temp; i += 2)
        while (temp % i == 0) {
            factors[(*factor_count)++] = i;
            temp /= i;
        }
    
    if (temp > 1)
        factors[(*factor_count)++] = temp;
}

StatusCode has_finite_representation(int base, int* results, int count, ...) {
    if (base < 2)
        return INVALID_BASE;
    
    if (results == NULL)
        return INVALID_FRACTION;
    
    int base_factors[20];
    int base_factor_count = 0;
    factorize_number(base, base_factors, &base_factor_count);
    va_list args;
    va_start(args, count);
    
    for (int i = 0; i < count; i++) {
        double fraction = va_arg(args, double);
        
        if (fraction <= 0.0 || fraction >= 1.0) {
            results[i] = 0;
            continue;
        }
        
        long long numerator, denominator;
        StatusCode status = float_to_fraction(fraction, &numerator, &denominator);
        
        if (status != SUCCESS) {
            results[i] = 0;
            continue;
        }

        long long temp_denom = denominator;
        
        for (int j = 0; j < base_factor_count && temp_denom > 1; j++) {
            int factor = base_factors[j];
            while (temp_denom % factor == 0)
                temp_denom /= factor;
        }

        results[i] = (temp_denom == 1) ? 1 : 0;
    }
    
    va_end(args);
    return SUCCESS;
}