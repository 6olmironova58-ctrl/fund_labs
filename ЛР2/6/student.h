#include <stdio.h>
#ifndef STUDENT_H
#define STUDENT_H

typedef struct {
    unsigned int id;
	char* firstName;
	char* lastName;
	char* group;
	unsigned char* grades;
    size_t gradesCount;
} Student;

typedef enum {
    SUCCESS = 0,
    ERROR_MEMORY_ALLOCATION = 1,
    ERROR_INVALID_INPUT = 2,
    ERROR_FILE_OPEN = 3,
    ERROR_INVALID_DATA = 4,
    ERROR_STUDENT_NOT_FOUND = 5,
    ERROR_INVALID_COMMAND = 6
} StatusCode;

StatusCode studentInit(Student* student, unsigned int id, const char* firstName, 
                       const char* lastName, const char* group, 
                       const unsigned char* grades, size_t gradesCount);
void studentFree(Student* student);
StatusCode studentCopy(const Student* src, Student* dest);

int validID(int id);
int validName(const char* name);
int validGroup(const char* group);
int validGrade(unsigned char grade);

double Average(const Student* student);

int compareById(const void* a, const void* b);
int compareByLastName(const void* a, const void* b);
int compareByFirstName(const void* a, const void* b);
int compareByGroup(const void* a, const void* b);

#endif