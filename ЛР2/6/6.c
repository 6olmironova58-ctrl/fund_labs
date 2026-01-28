#include "student.h"
#include "studentManager.h"
#include "file_oper.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printMenu() {
    printf("\n=== Система управления студентами ===\n");
    printf("1. Найти студента по ID\n");
    printf("2. Найти студента по фамилии\n");
    printf("3. Найти студента по имени\n");
    printf("4. Найти студентов по группе\n");
    printf("5. Сортировать студентов по ID\n");
    printf("6. Сортировать студентов по фамилии\n");
    printf("7. Сортировать студентов по имени\n");
    printf("8. Сортировать студентов по группе\n");
    printf("9. Записать студента по ID в файл трассировки\n");
    printf("10. Записать студентов выше среднего в файл трассировки\n");
    printf("11. Показать всех студентов\n");
    printf("0. Выход\n");
    printf("Выберите опцию: ");
}

StatusCode readString(char* buffer, size_t buffer_size) {
    if (fgets(buffer, buffer_size, stdin) == NULL) {
        return ERROR_INVALID_INPUT;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    return SUCCESS;
}

StatusCode readUnsignedInt(unsigned int* value) {
    char buffer[50];
    StatusCode status = readString(buffer, sizeof(buffer));
    if (status != SUCCESS)
        return status;
    
    char* endptr;
    long result = strtol(buffer, &endptr, 10);
    if (endptr == buffer || *endptr != '\0' || result < 0)
        return ERROR_INVALID_INPUT;
    
    *value = (unsigned int)result;
    return SUCCESS;
}

void printStudents(const Student* result, const unsigned int count) {
    printf("Найдено %u студент(ов):\n", count);
            for (size_t i = 0; i < count; i++) {
                double avg = Average(&result[i]);
                printf("ID: %u, Имя: %s %s, Группа: %s, Средний балл: %.2f\n",
                       result[i].id, result[i].firstName, result[i].lastName,
                       result[i].group, avg);
            }
}

void handleFindById(StudentManager* manager) {
    unsigned int id;
    printf("Введите ID студента: \n");
    StatusCode status = readUnsignedInt(&id);

    Student* result = NULL;
    size_t count = 0;
    if (status == SUCCESS)
        status = findID(manager, id, &result, &count);
    
    switch (status) {
        case SUCCESS:
            printStudents(result, count);
            
            for (size_t i = 0; i < count; i++)
                studentFree(&result[i]);
            free(result);
            break;
            
        case ERROR_STUDENT_NOT_FOUND:
            printf("Студент не найден.\n");
            break;
            
        default:
            printf("Ошибка при поиске.\n");
            break;
    }
}

void handleFindByLastName(StudentManager* manager) {
    char lastName[50];
    printf("Введите фамилию студента: ");
    StatusCode status = readString(lastName, sizeof(lastName));
    
    Student* result = NULL;
    size_t count = 0;
    if (status == SUCCESS)
        status = findLastName(manager, lastName, &result, &count);
    
    switch (status) {
        case SUCCESS:
            printStudents(result, count);
            
            for (size_t i = 0; i < count; i++)
                studentFree(&result[i]);
            free(result);
            break;
            
        case ERROR_STUDENT_NOT_FOUND:
            printf("Студент не найден.\n");
            break;
            
        default:
            printf("Ошибка при поиске.\n");
            break;
    }
}

void handleFindByFirstName(StudentManager* manager) {
    char firstName[50];
    printf("Введите имя студента: ");
    StatusCode status = readString(firstName, sizeof(firstName));

    
    Student* result = NULL;
    size_t count = 0;
    if (status == SUCCESS)
        status = findFirstName(manager, firstName, &result, &count);
    
    switch (status) {
        case SUCCESS:
            printStudents(result, count);
            
            for (size_t i = 0; i < count; i++)
                studentFree(&result[i]);
            free(result);
            break;
            
        case ERROR_STUDENT_NOT_FOUND:
            printf("Студент не найден\n");
            break;
            
        default:
            printf("Ошибка при поиске\n");
            break;
    }
}

void handleFindByGroup(StudentManager* manager) {
    char group[50];
    printf("Введите группу студента: ");
    StatusCode status = readString(group, sizeof(group));

    
    Student* result = NULL;
    size_t count = 0;
    if (status == SUCCESS)
        status = findGroupNumber(manager, group, &result, &count);
    
    switch (status) {
        case SUCCESS:
            printStudents(result, count);
            
            for (size_t i = 0; i < count; i++)
                studentFree(&result[i]);
            free(result);
            break;
            
        case ERROR_STUDENT_NOT_FOUND:
            printf("Студенты в группе '%s' не найдены\n", group);
            break;
            
        default:
            printf("Ошибка при поиске\n");
            break;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Использование: <имя программы> <входной файл> [файл трассировки]\n");
        return 1;
    }

    const char* inputFile = argv[1];
    const char* traceFile = argc > 2 ? argv[2] : NULL;
    if (traceFile) {
        FILE* trace = fopen(traceFile, "w");
        fclose(trace);
    }
    
    StudentManager manager;
    StatusCode status = managerInit(&manager, 10);
    
    if (status != SUCCESS) {
        printf("Ошибка при создании журнала студентов\n");
        return 1;
    }
    
    status = loadFromFile(&manager, inputFile);
    switch (status) {
        case SUCCESS:
            printf("Успешно загружено %zu студентов из %s\n", manager.count, inputFile);
            break;
        case ERROR_FILE_OPEN:
            printf("Ошибка: невозможно открыть файл %s\n", inputFile);
            managerFree(&manager);
            return status;
        case ERROR_INVALID_DATA:
            printf("Ошибка: Неверные данные в файле %s\n", inputFile);
            return status;
        default:
            printf("Ошибка загрузки данных из файла\n");
            return status;
    }
    
    long long choice;
    do {
        printMenu();
        char input[100];
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Ошибка: ничего нет\n");
        }
            
        input[strcspn(input, "\n")] = '\0';

        char *endptr;
        choice = strtoll(input, &endptr, 10);
            
        if (*endptr != '\0') printf("Ошибка: ничего нет\n");
        
        switch(choice) {
            case 1:
                handleFindById(&manager);
                break;
            case 2:
                handleFindByLastName(&manager);
                break;
            case 3:
                handleFindByFirstName(&manager);
                break;
            case 4:
                handleFindByGroup(&manager);
                break;
            case 5:
                sortID(&manager);
                printf("Студенты отсортированы по ID\n");
                break;
            case 6:
                sortLastName(&manager);
                printf("Студенты отсортированы по фамилии\n");
                break;
            case 7:
                sortFirstName(&manager);
                printf("Студенты отсортированы по имени\n");
                break;
            case 8:
                sortGroup(&manager);
                printf("Студенты отсортированы по группе\n");
                break;
            case 9:
                {
                    unsigned int id;
                    printf("Введите ID студента для записи в файл трассировки: ");
                    StatusCode status = readUnsignedInt(&id);
                    if (status == SUCCESS)
                        status = exportById(&manager, id, traceFile);
                    else {
                        printf("Ошибка id.\n");
                        break;
                    }

                    if (status == SUCCESS) {
                        printf("Данные студента записаны в %s\n", traceFile);
                    } else if (status == ERROR_STUDENT_NOT_FOUND) {
                        printf("Студент с ID %u не найден.\n", id);
                    } else {
                        printf("Ошибка записи в файл.\n");
                    }
                    }
                break;
            case 10:
                status = exportAboveAverage(&manager, traceFile);
                if (status == SUCCESS) {
                    printf("Студенты выше среднего записаны в %s\n", traceFile);
                } else {
                    printf("Ошибка записи в файл.\n");
                }
                break;
            case 11:
                printStudents(manager.students, manager.count);
                break;
            case 0:
                printf("Выход...\n");
                break;
            default:
                printf("Неверная опция.\n");
                break;
        }
    } while (choice != 0);
    

    if (traceFile) {
        FILE* trace = fopen(traceFile, "w");
        fclose(trace);
    }

    managerFree(&manager);
    return status;
}