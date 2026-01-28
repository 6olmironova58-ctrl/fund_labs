#include "func.h"
#include <math.h>
#include <stdio.h>

double methodTrapezoid(double (*f)(double, double), double epsilon, int n) {
    double h = 1.0 / n;
    double sum = 0.5 * (f(1, epsilon) + f(0, epsilon));
    for (int i = 1; i < n; i++) {
        sum += f(i * h, epsilon);
    }
    
    return sum * h;
}

double partitionSelection(double (*f)(double, double), double epsilon) {
    int n = 1;
    double I_old = methodTrapezoid(f, epsilon, n);
    double I_new;
    double math_error = 2.0 * epsilon;
    
    while (math_error >= epsilon) {
        n *= 2;
        I_new = methodTrapezoid(f, epsilon, n);
        math_error = fabs(I_new - I_old);  
        I_old = I_new;
    }
    return I_new;
}

double IntegA(double x, double epsilon) {
    if (x < epsilon) return 1.0;
    return log(x + 1) / x;
}

double IntegB(double x, double epsilon) {
    return exp(-x * x / 2.0);
}

double IntegC(double x, double epsilon) {
    if (1 - x < epsilon) return 0.0;
    return log(1.0 / (1 - x));
}

double IntegD(double x, double epsilon) {
    return pow(x, x);
}