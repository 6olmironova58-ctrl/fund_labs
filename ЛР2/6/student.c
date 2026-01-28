#include "student.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

StatusCode studentInit(Student* student, unsigned int id, const char* firstName, 
                       const char* lastName, const char* group, 
                       const unsigned char* grades, size_t gradesCount) {
    if (!student || !firstName || !lastName || !group || !grades || gradesCount == 0) {
        return ERROR_INVALID_INPUT;
    }

    if (!validName(firstName) || !validName(lastName) || !validGroup(group) || !validID(id))
        return ERROR_INVALID_DATA;

    for (size_t i = 0; i < gradesCount; i++) {
        if (!validGrade(grades[i]))
            return ERROR_INVALID_DATA;
    }

    student->firstName = malloc(strlen(firstName) + 1);
    student->lastName = malloc(strlen(lastName) + 1);
    student->group = malloc(strlen(group) + 1);
    student->grades = malloc(gradesCount * sizeof(unsigned char));
    
    if (!student->firstName || !student->lastName || !student->group || !student->grades) {
        studentFree(student);
        return ERROR_MEMORY_ALLOCATION;
    }

    student->id = id;
    strcpy(student->firstName, firstName);
    strcpy(student->lastName, lastName);
    strcpy(student->group, group);
    memcpy(student->grades, grades, gradesCount * sizeof(unsigned char));
    student->gradesCount = gradesCount;

    return SUCCESS;
}


void studentFree(Student* student) {
    if (student) {
        free(student->firstName);
        free(student->lastName);
        free(student->group);
        free(student->grades);
        student->firstName = NULL;
        student->lastName = NULL;
        student->group = NULL;
        student->grades = NULL;
        student->gradesCount = 0;
    }
}

StatusCode studentCopy(const Student* src, Student* dest) {
    if (!src || !dest) {
        return ERROR_INVALID_INPUT;
    }

    return studentInit(dest, src->id,src->firstName, src->lastName, 
                        src->group, src->grades, src->gradesCount);

}

int validID(int id) {
    return id > 0;
}

int validName(const char* name) {
    if (!name || strlen(name) == 0) {
        return 0;
    }
    
    for (size_t i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i])) {
            return 0;
        }
    }
    return 1;
}


int validGroup(const char* group) {
    return group && strlen(group) > 0;
}

int validGrade(unsigned char grade) {
    return ((grade >= 1 && grade <= 5) || (grade >= 'A' && grade <= 'F' && grade != 'E'));
}

double Average(const Student* student) {
    if (!student || student->gradesCount == 0) {
        return 0.0;
    }
    
    double sum = 0.0;
    for (size_t i = 0; i < student->gradesCount; i++) {
        if (student->grades[i] >= 1 && student->grades[i] <= 5)
            sum += student->grades[i];
        else {
            if (student->grades[i] <= 'D')
                sum += student->grades[i] - 'A' + 5;
            else if (student->grades[i] == 'D') 
                sum += 1.0;
        }
    }
    
    return sum / student->gradesCount;
}

int compareById(const void* a, const void* b) {
    const Student* studA = (const Student*)a;
    const Student* studB = (const Student*)b;

    if (studA->id < studB->id) return -1;
    if (studA->id > studB->id) return 1;
    return 0;
}

int compareByLastName(const void* a, const void* b) {
    const Student* studA = (const Student*)a;
    const Student* studB = (const Student*)b;

    return strcmp(studA->lastName, studB->lastName);
}

int compareByFirstName(const void* a, const void* b) {
    const Student* studA = (const Student*)a;
    const Student* studB = (const Student*)b;

    return strcmp(studA->firstName, studB->firstName);
}

int compareByGroup(const void* a, const void* b) {
    const Student* studA = (const Student*)a;
    const Student* studB = (const Student*)b;

    return strcmp(studA->group, studB->group);
}