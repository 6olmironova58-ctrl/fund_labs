#include "validate.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

bool validateArgs(int argc, char *argv[]) {
    if (argc < 3 || argc > 4) {
        return false;
    }
    
    if (!validateFlag(argv[1])) {
        return false;
    }
    
    if (!validateFilePath(argv[2])) {
        return false;
    }
    
    if (isNFlag(argv[1]) && argc != 4) {
        return false;
    }
    
    if (!isNFlag(argv[1]) && (argc != 3 || !(strlen(argv[1]) != 3))) {
        return false;
    }
    
    return true;
}

bool validateFlag(const char *flag) {
    if (flag == NULL || strlen(flag) > 3) {
        return false;
    }
    
    if (flag[0] != '-' && flag[0] != '/') {
        return false;
    }
    char operation;
    if (isNFlag(flag) == false) 
        operation = flag[1];
    else
        operation = flag[2];
    return (operation == 'd' || operation == 'i' || operation == 's' || operation == 'a');
}

bool isNFlag(const char *flag) {
    return (flag != NULL && strlen(flag) == 3 && flag[1] == 'n');
}

bool validateFilePath(const char *path) {
    if (path == NULL || strlen(path) == 0)
        return false;

    if (strlen(path) > 255) 
        return false;
    
    for (size_t i = 0; i < strlen(path); i++)
        if (path[i] == '\0' || path[i] == '<' || path[i] == '>' || path[i] == '|' || \
    path[i] == '*' || path[i] == '?' || path[i] == '"') 
            return false;
    
    return true;
}
