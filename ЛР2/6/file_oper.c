#include "file_oper.h"
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

StatusCode loadFromFile(StudentManager* manager, const char* filename) {
    if (!manager || !filename)
        return ERROR_INVALID_INPUT;

    FILE* file = fopen(filename, "r");
    if (!file) 
        return ERROR_FILE_OPEN;

    char buffer[256];
    int id;
    char first_name[50], last_name[50], group[50];
    unsigned char grades[5];
    int grades_read;

    while (fgets(buffer, sizeof(buffer), file)) {
        grades_read = sscanf(buffer, "%d %49s %49s %49s %c %c %c %c %c", 
                           &id, first_name, last_name, group, 
                           (char*)&grades[0], (char*)&grades[1], 
                           (char*)&grades[2], (char*)&grades[3], 
                           (char*)&grades[4]);
        
        if (grades_read == 9) {
            Student student;
            
            for (int i = 0; i < 5; i++) {
                if (isdigit(grades[i])) {
                    grades[i] = grades[i] - '0';
                }
            }
            
            StatusCode status = studentInit(&student, id, first_name, last_name, group, 
                                           grades, 5);
            
            if (status == SUCCESS) {
                status = managerAddStudent(manager, &student);
                studentFree(&student);
            }

            if (status != SUCCESS) {
                fclose(file);
                managerFree(manager);
                return status;
            }
        } else {
            continue;
        }
    }
    
    fclose(file);
    
    if (manager->count == 0) {
        return ERROR_STUDENT_NOT_FOUND;
    }
    
    return SUCCESS;
}

StatusCode exportById(const StudentManager* manager, unsigned int id,
                               const char* filename) {
    if (!manager || !filename)
        return ERROR_INVALID_INPUT;
    
    Student* students = NULL;
    size_t count = 0;
    StatusCode status = findID(manager, id, &students, &count);
    if (status != SUCCESS) {
        return status;
    }
    
    FILE* file = fopen(filename, "a");
    if (!file) {
        for (size_t i = 0; i < count; i++) {
            studentFree(&students[i]);
        }
        free(students);
        return ERROR_FILE_OPEN;
    }
    
    status = writeStudentsToFile(students, count, file);
    
    fclose(file);
    for (size_t i = 0; i < count; i++) {
        studentFree(&students[i]);
    }
    free(students);
    
    return status;
}

StatusCode exportAboveAverage(const StudentManager* manager, const char* filename) {
    if (!manager || !filename)
        return ERROR_INVALID_INPUT;
    
    Student* students = NULL;
    size_t count = 0;
    double overall_average = overallAverage(manager);
    StatusCode status = findAboveAverage(manager, overall_average, &students, &count);
    if (status != SUCCESS && status != ERROR_STUDENT_NOT_FOUND)
        return status;
    
    FILE* file = fopen(filename, "a");
    if (!file) {
        if (students) {
            for (size_t i = 0; i < count; i++) {
                studentFree(&students[i]);
            }
            free(students);
        }
        return ERROR_FILE_OPEN;
    }
    
    if (count > 0) {
        status = writeAboveAverage(students, count, overall_average, file);
    } else {
        fprintf(file, "No students found with average above overall average (%.2f)\n", 
                overall_average);
        status = SUCCESS;
    }
    
    fclose(file);
    if (students) {
        for (size_t i = 0; i < count; i++) {
            studentFree(&students[i]);
        }
        free(students);
    }
    
    return status;
}

StatusCode writeStudentsToFile(const Student* students, size_t count, FILE* file) {
    if (!students || !file)
        return ERROR_INVALID_INPUT;

    for (size_t i = 0; i < count; i++) {
        const Student* stud = &students[i];
        double average = Average(stud);
        fprintf(file, "ID: %u\n", stud->id);
        fprintf(file, "Name: %s %s\n", stud->firstName, stud->lastName);
        fprintf(file, "Group: %s\n", stud->group);
        fprintf(file, "Average grade: %.2f\n\n", average);
    }

    return SUCCESS;
}
                
StatusCode writeAboveAverage(const Student* students, size_t count, 
                            double overall_average, FILE* file) {
    if (!students || !file)
        return ERROR_INVALID_INPUT;

    for (size_t i = 0; i < count; i++) {
        const Student* stud = &students[i];
        double average = Average(stud);
        fprintf(file, "Name: %s %s\n", stud->firstName, stud->lastName);
        fprintf(file, "Average grade: %.2f\n\n", average);
    }

    return SUCCESS;                            
}