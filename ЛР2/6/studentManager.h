#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"

typedef struct {
    Student* students;
    size_t count;
    size_t capacity;
} StudentManager;

StatusCode managerInit(StudentManager* manager, size_t initialCapacity);
void managerFree(StudentManager* manager);
StatusCode managerAddStudent(StudentManager* manager, const Student* student);


StatusCode findID(const StudentManager* manager, unsigned int id, 
                             Student** result, size_t* resultCount);
StatusCode findLastName(const StudentManager* manager, const char* lastName, 
                                    Student** result, size_t* resultCount);
StatusCode findFirstName(const StudentManager* manager, const char* firstName, 
                                     Student** result, size_t* resultCount);
StatusCode findGroupNumber(const StudentManager* manager, const char* group, 
                               Student** result, size_t* resultCount);
StatusCode findAboveAverage(const StudentManager* manager, double overallAverage,
                               Student** result, size_t* resultCount);

void sortID(StudentManager* manager);
void sortLastName(StudentManager* manager);
void sortFirstName(StudentManager* manager);
void sortGroup(StudentManager* manager);

double overallAverage(const StudentManager* manager);

#endif