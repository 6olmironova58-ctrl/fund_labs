#ifndef validate_H
#define validate_H

#include <stdbool.h>

bool validateArgc(int argc, const char* flag);
bool validateFlag(const char* flag);
bool validateNumber(const char* str, bool isFloat);
bool validateE(double epsilon);
bool validateNoZero(int num);
bool validateTriangleSides(double a, double b, double c);
bool parseDouble(const char* str, double* result);
bool parseInt(const char* str, int* result);


#endif