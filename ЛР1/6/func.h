#ifndef func_H
#define func_H

double methodTrapezoid(double (*f)(double, double), double epsilon, int n);
double partitionSelection(double (*f)(double, double), double epsilon);
double IntegA(double x, double epsilon);
double IntegB(double x, double epsilon);
double IntegC(double x, double epsilon);
double IntegD(double x, double epsilon);

#endif