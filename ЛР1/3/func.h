#ifndef func_H
#define func_H

#include <stdbool.h>

static void solveQuadratic(double a, double b, double c, double epsilon, 
                           int* solutions, double* root1, double* root2);
void solveQuadraticPermutations(double epsilon, double a, double b, double c);
bool checkMultiple(int a, int b);
bool checkRightTriangle(double epsilon, double a, double b, double c);

#endif