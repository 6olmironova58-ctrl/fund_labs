#include "func.h"
#include "macros_for_errno.h"
#include <stddef.h>

//a
void* memchr(const void *str, int c, size_t n) {
    if (str == NULL)
        return NULL;
    
    const unsigned char* ptr = (const unsigned char*)str;
    unsigned char target = (unsigned char)c;
    
    for (size_t i = 0; i < n; i++) {
        if (ptr[i] == target)
            return (void*)(ptr + i);
    }
    
    return NULL;
}

//b
int memcmp(const void *str1, const void *str2, size_t n) {
    if ((str1 == NULL) || (str2 == NULL))
        return 0;

    const unsigned char* ptr1 = (const unsigned char*)str1;
    const unsigned char* ptr2 = (const unsigned char*)str2;

    for (size_t i = 0; i < n; i++) {
        if (ptr1[i] != ptr2[i]) {
            if (ptr1[i] < ptr2[i]) 
                return -1;
            else if (ptr1[i] > ptr2[i])
                return 1;
        }
    }

    return 0;
}

//c
void *memcpy(void *dest, const void *src, size_t n) {
    if ((dest == NULL) || (src == NULL) || n == 0) 
        return dest;

    unsigned char* dest_ptr = (unsigned char*)dest;
    const unsigned char* src_ptr = (const unsigned char*)src;

    for (size_t i = 0; i < n; i++)
        dest_ptr[i] = src_ptr[i];
    
    return dest;
}

//d
void *memset(void *str, int c, size_t n) {
    if (str == NULL)
        return NULL;
    
    unsigned char* ptr = (unsigned char*)str;
    unsigned char value = (unsigned char)c;

    for (size_t i = 0; i < n; i++)
        ptr[i] = value;

    return str;
}

//e
char *strncat(char *dest, const char *src, size_t n) {
    if ((dest == NULL) || (src == NULL))
        return NULL;

    char *dest_start = dest;

    while (*dest != '\0')
        dest++;

    for (size_t i = 0; i < n && src[i] != '\0'; i++)
        dest[i] = src[i];

    *dest =  '\0';

    return dest_start;
}

//f
char *strchr(const char *str, int c) {
    if (str == NULL)
        return NULL;

    unsigned char target = (unsigned char)c;
    
    while (*str != '\0') {
        if (*str == target)
            return (char*)str;
        str++;
    }
    
    return NULL;
}

//g
int strncmp(const char *str1, const char *str2, size_t n) {
    if ((str1 == NULL) || (str2 == NULL))
        return 0;

    for (size_t i = 0; i < n && str1[i] != '\0' && str2[i] != '\0'; i++) {
        if (str1[i] < str2[i])
            return -1;
        else if (str1[i] > str2[i])
            return 1;
    }

    return 0;
}

//h
char *strncpy(char *dest, const char *src, size_t n) {
    if ((dest == NULL) || (src == NULL) || n == 0) 
        return dest;

    size_t i = 0;
    for (; i < n && src[i] != '\0'; i++)
        dest[i] = src[i];

    for (; i < n; i++)
        dest[i] = '\0';
    
    return dest;
}

//i
size_t strcspn(const char *str1, const char *str2) {
    if ((str1 == NULL) || (str2 == NULL))
        return 0;
    size_t c = 0;
    
    while (*str1 != '\0') {
        const char *ptr2 = str2;
        while (*ptr2 != '\0') {
            if (*str1 == *ptr2) 
                return c;
            ptr2++;
            }
        c++;
        str1++;
    }
    
    return c;
}

//j
char *strerror(int errnum) {
    const char* error_messages[] = ERROR_MESSAGES;

    #ifdef __APPLE__
        #define MAX_ERRNO 107
    #elif __linux__ 
        #define MAX_ERRNO 133
    #endif

    if (errnum < 0 || errnum > MAX_ERRNO) {
        return "Unknown error";
    }

    return (char*)error_messages[errnum];
}

//k
size_t strlen(const char *str) {
    if (str == NULL)
        return 0;
    
    size_t c = 0;

    while (*str != '\0'){
        str++;
        c++;
    }
    return c;
}

//l
char *strpbrk(const char *str1, const char *str2) {
    if ((str1 == NULL) || (str2 == NULL))
        return NULL;

    while (*str1 != '\0') {
        const char *ptr2 = str2;
        while (*ptr2 != '\0') {
            if (*str1 == *ptr2)
                return (char*)str1;
            ptr2++;
        }
    str1++;
    }

    return NULL;
}

//m
char *strrchr(const char *str, int c){
    if (str == NULL)
        return NULL;

    const char* last = NULL;
    unsigned char target = (unsigned char)c;
  
    while (*str != '\0') {
        if (*str == target)
            last = str;
        str++;
    }

    if ((char)target == '\0')
        return (char*)str;
    
    return (char*)last;
}

//n
char *strstr(const char *haystack, const char *needle){
    if (haystack == NULL || needle == NULL)
        return NULL;

    if (*needle == '\0') 
        return (char *)haystack;

	for (int i = 0; haystack[i] != '\0'; i++) {
        int j = 0;
        while (needle[j] != '\0' && haystack[i + j] != '\0' && 
               haystack[i + j] == needle[j]) {
            j++;
        }
        if (needle[j] == '\0') {
            return (char *)(haystack + i);
        }
        if (haystack[i + j] == '\0') {
            return NULL;
        }
    }
	return NULL;
}

//o
int isDelim(const char c, const char*delim) {
    while (*delim != '\0') {
        if (c == *delim)
            return 1;
        delim++;
    }
    return 0;
}

char *strtok(char *str, const char *delim) {
    static char* save_str = NULL;
    
    if (str == NULL) {
        str = save_str;
        if (str == NULL) {
            return NULL;
        }
    }

    while (*str != '\0' && isDelim(*str, delim)) {
        str++;
    }

    if (*str == '\0') {
        save_str = NULL;
        return NULL;
    }

    char* token = str;
    while (*str != '\0' && !isDelim(*str, delim)) {
        str++;
    }

    if (*str == '\0') {
        save_str = NULL;
    } 
    else {
        *str = '\0';
        save_str = str + 1;
    }

    return token;
}