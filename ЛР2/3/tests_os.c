#include <stdio.h>
#include <string.h>
#include "overprintf.h"

int main() {
    char buffer[256];
    
    printf("=== Testing oversprintf ===\n\n");
    
    // Test 1: Roman numerals %Ro
    printf("1. Roman numerals:\n");
    oversprintf(buffer, "Number: %Ro", 1994);
    printf("1994 -> %s\n", buffer);
    
    oversprintf(buffer, "Max: %Ro", 3999);
    printf("3999 -> %s\n", buffer);
    
    oversprintf(buffer, "Min: %Ro", 1);
    printf("1 -> %s\n", buffer);
    
    oversprintf(buffer, "Error: %Ro", 0);
    printf("0 -> %s\n\n", buffer);
    
    // Test 2: Zeckendorf %Zr
    printf("2. Zeckendorf representation:\n");
    oversprintf(buffer, "Zeck: %Zr", 10);
    printf("10 -> %s\n", buffer);
    
    oversprintf(buffer, "Zero: %Zr", 0);
    printf("0 -> %s\n", buffer);
    
    oversprintf(buffer, "Big: %Zr", 100);
    printf("100 -> %s\n\n", buffer);
    
    // Test 3: Base conversion lowercase %Cv
    printf("3. Base conversion (lowercase):\n");
    oversprintf(buffer, "Binary: %Cv", 10, 2);
    printf("10 in base 2 -> %s\n", buffer);
    
    oversprintf(buffer, "Zero: %Cv", 0, 16);
    printf("0 in base 16 -> %s\n", buffer);
    
    oversprintf(buffer, "Hex: %Cv", 255, 16);
    printf("255 in base 16 -> %s\n", buffer);
    
    oversprintf(buffer, "Invalid: %Cv", 10, 1);
    printf("10 in base 1 -> %s\n\n", buffer);
    
    // Test 4: Base conversion uppercase %CV
    printf("4. Base conversion (uppercase):\n");
    oversprintf(buffer, "Hex: %CV", 255, 16);
    printf("255 in base 16 -> %s\n", buffer);
    
    oversprintf(buffer, "Negative: %CV", -255, 16);
    printf("-255 in base 16 -> %s\n", buffer);
    
    oversprintf(buffer, "Octal: %CV", 63, 8);
    printf("63 in base 8 -> %s\n", buffer);
    
    oversprintf(buffer, "Big base: %CV", 100, 37);
    printf("100 in base 37 -> %s\n\n", buffer);
    
    // Test 5: String to int lowercase %to
    printf("5. String to int (lowercase):\n");
    oversprintf(buffer, "Result: %to", "ff", 16);
    printf("\"ff\" from base 16 -> %s\n", buffer);
    
    oversprintf(buffer, "Empty: %to", "", 10);
    printf("\"\" from base 10 -> %s\n", buffer);
    
    oversprintf(buffer, "Binary: %to", "1010", 2);
    printf("\"1010\" from base 2 -> %s\n", buffer);
    
    oversprintf(buffer, "Invalid: %to", "12g", 16);
    printf("\"12g\" from base 16 -> %s\n\n", buffer);
    
    // Test 6: String to int uppercase %TO
    printf("6. String to int (uppercase):\n");
    oversprintf(buffer, "Result: %TO", "FF", 16);
    printf("\"FF\" from base 16 -> %s\n", buffer);
    
    oversprintf(buffer, "Max: %TO", "2147483647", 10);
    printf("\"2147483647\" from base 10 -> %s\n", buffer);
    
    oversprintf(buffer, "Negative: %TO", "-255", 10);
    printf("\"-255\" from base 10 -> %s\n", buffer);
    
    oversprintf(buffer, "Wrong case: %TO", "ff", 16);
    printf("\"ff\" from base 16 -> %s\n\n", buffer);
    
    // Test 7: Memory dump %m
    printf("7. Memory dump:\n");
    oversprintf(buffer, "Int: %mi", 10);
    printf("int 10 -> %s\n", buffer);
    
    oversprintf(buffer, "Zero: %mi", 0);
    printf("int 0 -> %s\n", buffer);
    
    oversprintf(buffer, "Float: %mf", 3.14f);
    printf("float 3.14 -> %s\n", buffer);
    
    oversprintf(buffer, "Invalid: %mx", 10);
    printf("invalid type -> %s\n\n", buffer);
    
    // Test 8: Multiple specifiers
    printf("8. Multiple specifiers:\n");
    printf("Roman: %%Ro, Zeck: %%Zr, Hex: %%CV, 2024, 100, 255, 16\n");
    oversprintf(buffer, "Roman: %Ro, Zeck: %Zr, Hex: %CV", 2024, 100, 255, 16);
    printf("Multiple -> %s\n\n", buffer);
    
    printf("Roman:%%Ro, Rest:%%*.*f, Str:%%s%%d , 66, 8, 2, 3.14159, f, 1\n");
    oversprintf(buffer, "Roman:%Ro, Rest:%*.*f, Str:%s%d ", 66, 8, 2, 3.14159, "f", 1);
    printf("Mixed -> %s\n\n", buffer);
    
    // Test 9: Standard output
    printf("9. Standard output tests:\n");
    int result = oversprintf(buffer, "Stdout equivalent: %Ro", 99);
    printf("Result: %s (chars written: %d)\n", buffer, result);
    
    // Test 10: Error cases
    printf("10. Error cases:\n");
    result = oversprintf(NULL, "Test %Ro", 10);
    printf("NULL buffer -> return value: %d\n", result);
    
    result = oversprintf(buffer, NULL);
    printf("NULL format -> return value: %d\n", result);
    
    printf("\n=== All tests completed ===\n");
    
    return 0;
}