#ifndef FILE_OPER_H
#define FILE_OPER_H

#include "student.h"
#include "studentManager.h"

StatusCode loadFromFile(StudentManager* manager, const char* filename);

StatusCode exportById(const StudentManager* manager, unsigned int id,
                               const char* filename);
StatusCode exportAboveAverage(const StudentManager* manager, const char* filename);

StatusCode writeStudentsToFile(const Student* students, size_t count, FILE* file);
StatusCode writeAboveAverage(const Student* students, size_t count, 
                            double overall_average, FILE* file);

#endif