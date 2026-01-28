#include "func.h"
#include <math.h>
#include <stdio.h>

static void solveQuadratic(double a, double b, double c, double epsilon, 
                           int* solutions, double* root1, double* root2) {
    *solutions = 0;
    *root1 = 0;
    *root2 = 0;
    
    if (fabs(a) < epsilon) {
        if (fabs(b) < epsilon) {
            *solutions = 0;
        } else {
            *solutions = 1;
            *root1 = -c / b;
        }
        return;
    }
    
    double discriminant = b * b - 4 * a * c;
    
    if (fabs(discriminant) < epsilon) {
        *solutions = 1;
        *root1 = -b / (2 * a);
    } else if (discriminant > 0) {
        *solutions = 2;
        *root1 = (-b + sqrt(discriminant)) / (2 * a);
        *root2 = (-b - sqrt(discriminant)) / (2 * a);
    } else {
        *solutions = 0;
    }
}

void solveQuadraticPermutations(double epsilon, double a, double b, double c) {
    double coefficients[3] = {a, b, c};

    if ((a == b) && (a == c)) {
        printf("Коэффициенты: a=%.6f, b=%.6f, c=%.6f\n", 
                       coefficients[0], coefficients[1], coefficients[2]);

        if (fabs(a) < epsilon) {
            printf("Бесконечно много решений");
            return;
        }    
        int solutions;
        double root1, root2;
        solveQuadratic(coefficients[0], coefficients[1], coefficients[2], 
                        epsilon, &solutions, &root1, &root2);
        
        switch (solutions) {
            case 0:
                printf("Нет действительных корней\n");
                break;
            case 1:
                printf("Один корень: x=%.6f\n", root1);
                break;
            case 2:
                printf("Два корня: x1=%.6f, x2=%.6f\n", root1, root2);
                break;
        }
        return;
    }
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (j == i) 
                continue;
            for (int k = 0; k < 3; k++) {
                if (k == i || k == j) 
                    continue;
                
                printf("Коэффициенты: a=%.6f, b=%.6f, c=%.6f\n", 
                       coefficients[i], coefficients[j], coefficients[k]);
                
                int solutions;
                double root1, root2;
                solveQuadratic(coefficients[i], coefficients[j], coefficients[k], 
                               epsilon, &solutions, &root1, &root2);
                
                switch (solutions) {
                    case 0:
                        printf("Нет действительных корней\n");
                        break;
                    case 1:
                        printf("Один корень: x=%.6f\n", root1);
                        break;
                    case 2:
                        printf("Два корня: x1=%.6f, x2=%.6f\n", root1, root2);
                        break;
                }
                printf("\n");
            }
        }
    }
}

bool checkMultiple(int a, int b) {
    return b != 0 && a % b == 0;
}

bool checkRightTriangle(double epsilon, double a, double b, double c) {
    if (fabs(a * a + b * b - c * c) < epsilon) return true;
    if (fabs(a * a + c * c - b * b) < epsilon) return true;
    if (fabs(b * b + c * c - a * a) < epsilon) return true;
    return false;
}