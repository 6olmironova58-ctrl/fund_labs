#include "studentManager.h"
#include <string.h>
#include <stdlib.h>

StatusCode managerInit(StudentManager* manager, size_t initial_capacity) {
    if (!manager || initial_capacity == 0) {
        return ERROR_INVALID_INPUT;
    }

    manager->students = malloc(initial_capacity * sizeof(Student));
    if (!manager->students) {
        return ERROR_MEMORY_ALLOCATION;
    }

    manager->count = 0;
    manager->capacity = initial_capacity;
    
    return SUCCESS; 
}

void managerFree(StudentManager* manager) {
    if (manager) {
        for (size_t i = 0; i < manager->count; i++)
            studentFree(&manager->students[i]);
        free(manager->students);
        manager->students = NULL;
        manager->count = 0;
        manager->capacity = 0;
    }
}

StatusCode managerAddStudent(StudentManager* manager, const Student* student) {
    if (!manager || !student) {
        return ERROR_INVALID_INPUT;
    }

     if (manager->count >= manager->capacity) {
        size_t new_capacity = manager->capacity * 2;
        Student* new_students = realloc(manager->students, new_capacity * sizeof(Student));
        if (!new_students)
            return ERROR_MEMORY_ALLOCATION;
        manager->students = new_students;
        manager->capacity = new_capacity;
    }

    StatusCode status = studentCopy(student, &manager->students[manager->count]);
    if (status != SUCCESS) {
        return status;
    }
    
    manager->count++;
    return SUCCESS;
}

// Поиск студентов
StatusCode findID(const StudentManager* manager, unsigned int id, 
                             Student** result, size_t* resultCount) {
    if (!manager || !id || !result || !resultCount) {
        return ERROR_INVALID_INPUT;
    }
    
    *result = NULL;
    *resultCount = 0;

    size_t count = 0;
    for (size_t i = 0; i < manager->count; i++) {
        if (manager->students[i].id == id) {
            count++;
        }
    }
    
    if (count == 0) {
        return ERROR_STUDENT_NOT_FOUND;
    }
    
    *result = malloc(count * sizeof(Student));
    if (!*result) {
        return ERROR_MEMORY_ALLOCATION;
    }
    
    size_t index = 0;
    for (size_t i = 0; i < manager->count; i++) {
        if (manager->students[i].id == id) {
            StatusCode status = studentCopy(&manager->students[i], &(*result)[index]);
            if (status != SUCCESS) {
                for (size_t j = 0; j < index; j++) {
                    studentFree(&(*result)[j]);
                }
                free(*result);
                *result = NULL;
                return status;
            }
            index++;
        }
    }
    
    *resultCount = count;
    return SUCCESS;
}

StatusCode findLastName(const StudentManager* manager, const char* lastName, 
                                    Student** result, size_t* resultCount) {
    if (!manager || !lastName || !result || !resultCount)
        return ERROR_INVALID_INPUT;
    
    *result = NULL;
    *resultCount = 0;

    size_t count = 0;
    for (size_t i = 0; i < manager->count; i++) {
        if (strcmp(manager->students[i].lastName, lastName) == 0) {
            count++;
        }
    }
    
    if (count == 0)
        return ERROR_STUDENT_NOT_FOUND;
    
    *result = malloc(count * sizeof(Student));
    if (!*result)
        return ERROR_MEMORY_ALLOCATION;
    
    size_t index = 0;
    for (size_t i = 0; i < manager->count; i++) {
        if (strcmp(manager->students[i].lastName, lastName) == 0) {
            StatusCode status = studentCopy(&manager->students[i], &(*result)[index]);
            if (status != SUCCESS) {
                for (size_t j = 0; j < index; j++) {
                    studentFree(&(*result)[j]);
                }
                free(*result);
                *result = NULL;
                return status;
            }
            index++;
        }
    }
    
    *resultCount = count;
    return SUCCESS;
}

StatusCode findFirstName(const StudentManager* manager, const char* firstName, 
                                     Student** result, size_t* resultCount) {
    if (!manager || !firstName || !result || !resultCount)
        return ERROR_INVALID_INPUT;
    
    *result = NULL;
    *resultCount = 0;

    size_t count = 0;
    for (size_t i = 0; i < manager->count; i++)
        if (strcmp(manager->students[i].firstName, firstName) == 0)
            count++;
    
    if (count == 0) {
        return ERROR_STUDENT_NOT_FOUND;
    }
    
    *result = malloc(count * sizeof(Student));
    if (!*result)
        return ERROR_MEMORY_ALLOCATION;

    size_t index = 0;
    for (size_t i = 0; i < manager->count; i++) {
        if (strcmp(manager->students[i].firstName, firstName) == 0) {
            StatusCode status = studentCopy(&manager->students[i], &(*result)[index]);
            if (status != SUCCESS) {
                for (size_t j = 0; j < index; j++) {
                    studentFree(&(*result)[j]);
                }
                free(*result);
                *result = NULL;
                return status;
            }
            index++;
        }
    }
    
    *resultCount = count;
    return SUCCESS;
}

StatusCode findGroupNumber(const StudentManager* manager, const char* group, 
                               Student** result, size_t* resultCount) {
    if (!manager || !group || !result || !resultCount)
        return ERROR_INVALID_INPUT;
    
    *result = NULL;
    *resultCount = 0;

    size_t count = 0;
    for (size_t i = 0; i < manager->count; i++)
        if (strcmp(manager->students[i].group, group) == 0)
            count++;
    
    if (count == 0)
        return ERROR_STUDENT_NOT_FOUND;
    
    *result = malloc(count * sizeof(Student));
    if (!*result)
        return ERROR_MEMORY_ALLOCATION;
    
    size_t index = 0;
    for (size_t i = 0; i < manager->count; i++) {
        if (strcmp(manager->students[i].group, group) == 0) {
            StatusCode status = studentCopy(&manager->students[i], &(*result)[index]);
            if (status != SUCCESS) {
                for (size_t j = 0; j < index; j++) {
                    studentFree(&(*result)[j]);
                }
                free(*result);
                *result = NULL;
                return status;
            }
            index++;
        }
    }
    
    *resultCount = count;
    return SUCCESS;
}

StatusCode findAboveAverage(const StudentManager* manager, double overallAverage,
                               Student** result, size_t* resultCount) {
    if (!manager || !overallAverage || !result || !resultCount)
        return ERROR_INVALID_INPUT;
    
    *result = NULL;
    *resultCount = 0;

    size_t count = 0;
    for (size_t i = 0; i < manager->count; i++)
        if (Average(&manager->students[i]) > overallAverage)
            count++;

    if (count == 0)
        return ERROR_STUDENT_NOT_FOUND;
    
    *result = malloc(count * sizeof(Student));
    if (!*result)
        return ERROR_MEMORY_ALLOCATION;
    
    size_t index = 0;
    for (size_t i = 0; i < manager->count; i++) {
        if (Average(&manager->students[i]) > overallAverage) {
            StatusCode status = studentCopy(&manager->students[i], &(*result)[index]);
            if (status != SUCCESS) {
                for (size_t j = 0; j < index; j++) {
                    studentFree(&(*result)[j]);
                }
                free(*result);
                *result = NULL;
                return status;
            }
            index++;
        }
    }
    
    *resultCount = count;
    return SUCCESS;                            
}

// Сортировка студентов
void sortID(StudentManager* manager) {
    if (manager && manager->count > 0)
        qsort(manager->students, manager->count, sizeof(Student), compareById);
}

void sortLastName(StudentManager* manager) {
    if (manager && manager->count > 0)
        qsort(manager->students, manager->count, sizeof(Student), compareByLastName);
}

void sortFirstName(StudentManager* manager) {
    if (manager && manager->count > 0)
        qsort(manager->students, manager->count, sizeof(Student), compareByFirstName);
}

void sortGroup(StudentManager* manager) {
    if (manager && manager->count > 0)
        qsort(manager->students, manager->count, sizeof(Student), compareByGroup);
}

double overallAverage(const StudentManager* manager) {
    if (!manager || manager->count == 0) {
        return 0.0;
    }
    
    double total_sum = 0.0;
    size_t total_grades = 0;
    
    for (size_t i = 0; i < manager->count; i++) {
        double student_avg = Average(&manager->students[i]);
        total_sum += student_avg * manager->students[i].gradesCount;
        total_grades += manager->students[i].gradesCount;
    }
    
    return total_grades > 0 ? total_sum / total_grades : 0.0;
}