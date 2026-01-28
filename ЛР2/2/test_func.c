#include "func.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int main() {  
    // a
    printf("1. memchr - поиск символа в памяти:\n");
    {
        // Пример 1
        char str1[] = "Hello World!";
        char c1 = 'W';
        char *result1 = memchr(str1, c1, strlen(str1));
        if (result1) {
            printf("   Пример 1: символ '%c' найден на позиции %ld\n", c1, result1 - str1);
        }
        
        // Пример 2
        char str2[] = "abcdef";
        char c2 = 'd';
        char *result2 = memchr(str2, c2, 6);
        if (result2) {
            printf("   Пример 2: символ '%c' найден на позиции %ld\n", c2, result2 - str2);
        }
        
        // Пример 3
        char str[] = "anbbsbdbsdb123jgfr";
        int c = '1';
        char *result = memchr(str, c, 100);
        if (result) {
            printf("   Пример 3: символ '%c' найден на позиции %ld\n", c, result - str);
        } else {
            printf("   Пример 3: символ не найден\n");
        }
    }
    
    // b
    printf("2. memcmp - сравнение блоков памяти:\n");    
    {
        // Пример 1
        char str1_simple[] = "abc";
        char str2_simple[] = "abd";
        int result1 = memcmp(str1_simple, str2_simple, 3);
        printf("   Пример 1: '%s' vs '%s' = %d\n", str1_simple, str2_simple, result1);
        
        // Пример 2
        char str3_simple[] = "123";
        char str4_simple[] = "123";
        int result2 = memcmp(str3_simple, str4_simple, 3);
        printf("   Пример 2: '%s' vs '%s' = %d\n", str3_simple, str4_simple, result2);
        
        // Пример 3
        char str1[15] = "a0a0a000   g";
        char str2[15] = "a0a00a0a gh";
        int n = 14;
        int result = memcmp(str1, str2, n);
        printf("   Пример 3: сравнение %d символов = %d\n", n, result); 
    }
    
    // c
    printf("3. memcpy - копирование памяти:\n");    
    {
        // Пример 1
        char src1[] = "ABC";
        char dest1[10] = "";
        memcpy(dest1, src1, 4);
        printf("   Пример 1: '%s' -> '%s'\n", src1, dest1);
        
        // Пример 2
        char numbers[] = "12345";
        char copy[10];
        memcpy(copy, numbers, 5);
        copy[5] = '\0';
        printf("   Пример 2: скопировано '%s'\n", copy);
        
        // Пример 3
        char src[] = "Source 00 string00gbfgr";
        char dest[50] = "gfhh";
        memcpy(dest, src, 20);
        printf("   Пример 3: источник '%s'\n", src);
        printf("   Пример 3: приемник '%s'\n", dest);
    }
    
    // d
    printf("4. memset - заполнение памяти:\n");    
    {
        // Пример 1
        char buf1[10];
        memset(buf1, '*', 9);
        buf1[9] = '\0';
        printf("   Пример 1: заполнено '*' -> '%s'\n", buf1);
        
        // Пример 2
        char buf2[20] = "Hello";
        memset(buf2, '0', 5);
        printf("   Пример 2: заменено 5 символов -> '%s'\n", buf2);
        
        // Пример 3
        char buffer[20] = "123  h456 ghjj jfjd4";
        int c = 'A'; int n = 8;
        memset(buffer, c, n);
        printf("   Пример 3: заменено %d символов на '%c' -> '%s'\n", n, c, buffer); 
    }
    
    // e
    printf("5. strncat - конкатенация строк:\n");    
    {
        // Пример 1
        char dest1[50] = "Hello";
        char src1[] = " World";
        strncat(dest1, src1, 6);
        printf("   Пример 1: результат '%s'\n", dest1);
        
        // Пример 2
        char dest2[50] = "Start";
        char src2[] = "End!!!";
        strncat(dest2, src2, 3);
        printf("   Пример 2: добавлено 3 символа -> '%s'\n", dest2);
        
        // Пример 3
        char dest[50] = "Hellooooo";
        char src[] = " , World!";
        int n = 12;
        strncat(dest, src, n);
        printf("   Пример 3: добавлено %d символов -> '%s'\n", n, dest); 
    }
    
    // f
    printf("6. strchr - поиск первого вхождения:\n");    
    {
        // Пример 1
        char str1[] = "Hello";
        char *result1 = strchr(str1, 'l');
        if (result1) {
            printf("   Пример 1: первая 'l' на позиции %ld\n", result1 - str1);
        }
        
        // Пример 2
        char str2[] = "abcdef";
        char *result2 = strchr(str2, 'c');
        if (result2) {
            printf("   Пример 2: 'c' на позиции %ld\n", result2 - str2);
        }
        
        // Пример 3
        char str[] = "Hello, World!";
        int c = 'H';
        char *result = strchr(str, c);
        if (result) {
            printf("   Пример 3: символ '%c' на позиции %ld\n", c, result - str);
        } else {
            printf("   Пример 3: символ не найден\n");
        }
    }
    
    // g
    printf("7. strncmp - сравнение строк:\n");    
    {
        // Пример 1
        char s1[] = "apple";
        char s2[] = "apples";
        int res1 = strncmp(s1, s2, 5);
        printf("   Пример 1: '%s' vs '%s' = %d\n", s1, s2, res1);
        
        // Пример 2
        char s3[] = "test";
        char s4[] = "test";
        int res2 = strncmp(s3, s4, 4);
        printf("   Пример 2: '%s' vs '%s' = %d\n", s3, s4, res2);
        
        // Пример 3
        char str1[] = "aaabbbT fjj gf";
        char str2[] = "aaabbb7          ";
        int n = 16;
        int result = strncmp(str1, str2, n);
        printf("   Пример 3: сравнение %d символов = %d\n", n, result); 
    }
    
    // h
    printf("8. strncpy - копирование строк:\n");    
    {
        // Пример 1
        char src1[] = "Hello";
        char dest1[10];
        strncpy(dest1, src1, 5);
        dest1[5] = '\0';
        printf("   Пример 1: '%s' -> '%s'\n", src1, dest1);
        
        // Пример 2
        char src2[] = "Short";
        char dest2[10] = "LongText";
        strncpy(dest2, src2, 3);
        dest2[3] = '\0';
        printf("   Пример 2: частичное копирование -> '%s'\n", dest2);
        
        // Пример 3
        char src[] = "Hello, fellows!";
        char dest[11] = "aba";
        int n = 10;
        strncpy(dest, src, n);
        dest[10] = '\0';
        printf("   Пример 3: скопировано %d символов -> '%s'\n", n, dest); 
    }
    
    // i
    printf("9. strcspn - поиск отсутствующих символов:\n");    
    {
        // Пример 1
        char str1_simple[] = "abcdef";
        char str2_simple[] = "xyz";
        size_t res1 = strcspn(str1_simple, str2_simple);
        printf("   Пример 1: длина до первого совпадения = %zu\n", res1);
        
        // Пример 2
        char str3_simple[] = "hello123";
        char str4_simple[] = "123";
        size_t res2 = strcspn(str3_simple, str4_simple);
        printf("   Пример 2: длина до первого совпадения = %zu\n", res2);
        
        // Пример 3
        char str1[] = "wertyuikjhgf12fghj7sdfgh734";
        char str2[] = "1234567";
        size_t result = strcspn(str1, str2);
        printf("   Пример 3: длина до первого совпадения = %zu\n", result);
    }
    
    // j
    printf("10. strerror - тексты ошибок:\n");
    {
        // Пример 1
        printf("   Пример 1: ошибка 0 = %s\n", strerror(0));
        
        // Пример 2
        printf("   Пример 2: ошибка 1 = %s\n", strerror(1));
        
        // Пример 3
        int errnum = EFAULT;
        printf("   Пример 3: ошибка %d = %s\n", errnum, strerror(errnum));
    }
    
    // k
    printf("11. strlen - длина строки:\n");    
    {
        // Пример 1
        char str1[] = "Hi";
        printf("   Пример 1: '%s' = %zu\n", str1, strlen(str1));
        
        // Пример 2
        char str2[] = "";
        printf("   Пример 2: пустая строка = %zu\n", strlen(str2));
        
        // Пример 3
        char str[] = "Hello, Martians!";
        size_t result = strlen(str);
        printf("   Пример 3: '%s' = %zu\n", str, result);
    }
    
    // l
    printf("12. strpbrk - поиск любого символа:\n");    
    {
        // Пример 1
        char str1_simple[] = "Hello";
        char str2_simple[] = "aeiou";
        char *result1 = strpbrk(str1_simple, str2_simple);
        if (result1) {
            printf("   Пример 1: найден символ '%c'\n", *result1);
        }
        
        // Пример 2
        char str3_simple[] = "abc123";
        char str4_simple[] = "321";
        char *result2 = strpbrk(str3_simple, str4_simple);
        if (result2) {
            printf("   Пример 2: найден символ '%c'\n", *result2);
        }
        
        // Пример 3
        char str1[] = "Hello, World!";
        char str2[] = "!LLjf";
        char *result = strpbrk(str1, str2);
        if (result) {
            printf("   Пример 3: найден символ '%c'\n", *result);
        }
    }
    
    // m
    printf("13. strrchr - поиск последнего вхождения:\n");    
    {
        // Пример 1
        char str1[] = "Hello";
        char *result1 = strrchr(str1, 'l');
        if (result1) {
            printf("   Пример 1: последняя 'l' на позиции %ld\n", result1 - str1);
        }
        
        // Пример 2
        char str2[] = "abcabc";
        char *result2 = strrchr(str2, 'b');
        if (result2) {
            printf("   Пример 2: последняя 'b' на позиции %ld\n", result2 - str2);
        }
        
        // Пример 3
        char str[] = "Abababababababcgd 456d";
        int c = 'a';
        char *result = strrchr(str, c);
        if (result) {
            printf("   Пример 3: последний '%c' на позиции %ld\n", c, result - str);
        } 
    }
    
    // n
    printf("14. strstr - поиск подстроки:\n");    
    {
        // Пример 1
        char haystack1[] = "Hello World";
        char needle1[] = "World";
        char *result1 = strstr(haystack1, needle1);
        if (result1) {
            printf("   Пример 1: найдено '%s'\n", needle1);
        }
        
        // Пример 2
        char haystack2[] = "abcdef";
        char needle2[] = "cde";
        char *result2 = strstr(haystack2, needle2);
        if (result2) {
            printf("   Пример 2: найдена подстрока\n");
        }
        
        // Пример 3
        char haystack[] = "lala";
        char needle[] = "lala";
        char *result = strstr(haystack, needle);
        if (result) {
            printf("   Пример 3: найдена подстрока\n");
        }
    }
    
    // o
    printf("15. strtok - разделение строки:\n");
    {
        // Пример 1
        char str1[] = "apple,banana,orange";
        char *token1 = strtok(str1, ",");
        printf("   Пример 1: ");
        while (token1 != NULL) {
            printf("%s ", token1);
            token1 = strtok(NULL, ",");
        }
        printf("\n");
        
        // Пример 2
        char str2[] = "one two three";
        char *token2 = strtok(str2, " ");
        printf("   Пример 2: ");
        while (token2 != NULL) {
            printf("%s ", token2);
            token2 = strtok(NULL, " ");
        }
        printf("\n");
        
        // Пример 3
        char str[] = "Hello.World:Test lala";
        char *token = strtok(str, ",.:");
        printf("   Пример 3: ");
        while (token != NULL) {
            printf("%s ", token);
            token = strtok(NULL, ",. :");
        }
        printf("\n");
    }
    
    return 0;
}