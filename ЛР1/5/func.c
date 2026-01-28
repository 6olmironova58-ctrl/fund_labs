#include "func.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

//d
char* removeDigits(const char *str) {
    if (str == NULL) return NULL;
    
    size_t len = strlen(str);
    char *result = (char *)malloc(len + 1);
    if (result == NULL) return NULL;
    
    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        if (!isdigit((unsigned char)str[i])) {
            result[j++] = str[i];
        }
    }
    result[j] = '\0';
    
    return result;
}

//i
int countLatin(const char *str) {
    if (str == NULL) return 0;
    
    int count = 0;
    for (size_t i = 0; i < strlen(str); i++) {
        if (isalpha((unsigned char)str[i])) {
            count++;
        }
    }
    return count;
}

//s
int countSpecialC(const char *str) {
    if (str == NULL) return 0;
    
    int count = 0;
    for (size_t i = 0; i < strlen(str); i++) {
        unsigned char c = str[i];
        if (!isalpha(c) && !isdigit(c) && !isspace(c)) {
            count++;
        }
    }
    return count;
}


//a
char* replaceNoSixteen(const char *str) {
    if (str == NULL) return NULL;
    
    size_t len = strlen(str);
    char *result =(char *) malloc(len * 2 + 1);
    if (result == NULL) return NULL;
    
    size_t j = 0;
    for (size_t i = 0; i < len; i++) {
        if (isdigit((unsigned char)str[i])) {
            result[j++] = str[i];
        } else {
            j += sprintf(result + j, "%02X", (unsigned char)str[i]);
        }
    }
    result[j] = '\0';
    
    return result;
}