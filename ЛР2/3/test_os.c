#include "unity.h"
#include "overprintf.h"
#include "func.h"
#include <stdio.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

void test_Ro_roman_numerals(void) {
    char buffer[256];
    
    oversprintf(buffer, "Number: %Ro", 1994);
    TEST_ASSERT_EQUAL_STRING("Number: MCMXCIV", buffer);
    
    oversprintf(buffer, "Max: %Ro", 3999);
    TEST_ASSERT_EQUAL_STRING("Max: MMMCMXCIX", buffer);
    
    oversprintf(buffer, "Min: %Ro", 1);
    TEST_ASSERT_EQUAL_STRING("Min: I", buffer);
    
    oversprintf(buffer, "Error: %Ro", 0);
    TEST_ASSERT_EQUAL_STRING("Error: [ROMAN_ERROR]", buffer);
    
    oversprintf(buffer, "Test: %Ro", 42);
    TEST_ASSERT_EQUAL_STRING("Test: XLII", buffer);
}

void test_Zr_zeckendorf(void) {
    char buffer[256];
    
    oversprintf(buffer, "Zeck: %Zr", 10);
    TEST_ASSERT_EQUAL_STRING("Zeck: 01001", buffer);
    
    oversprintf(buffer, "Zero: %Zr", 0);
    TEST_ASSERT_EQUAL_STRING("Zero: 0", buffer);
    
    oversprintf(buffer, "Big: %Zr", 100);
    TEST_ASSERT_EQUAL_STRING("Big: 0010100001", buffer);
    
    // Тест 4: Ошибка - переполнение буфера
    char small_buffer[5];
    int result = oversprintf(small_buffer, "%Zr", 100);
    TEST_ASSERT(result > 0);
}

void test_Cv_base_lowercase(void) {
    char buffer[256];
    
    oversprintf(buffer, "Binary: %Cv", 10, 2);
    TEST_ASSERT_EQUAL_STRING("Binary: 1010", buffer);
    
    oversprintf(buffer, "Zero: %Cv", 0, 16);
    TEST_ASSERT_EQUAL_STRING("Zero: 0", buffer);
    
    oversprintf(buffer, "Hex: %Cv", 255, 16);
    TEST_ASSERT_EQUAL_STRING("Hex: ff", buffer);
    
    // Тест 4: Ошибка - неверное основание
    oversprintf(buffer, "Small base: %Cv", 10, 1);
    TEST_ASSERT_EQUAL_STRING("Small base: 10", buffer);
}

void test_CV_base_uppercase(void) {
    char buffer[256];

    oversprintf(buffer, "Hex: %CV", 255, 16);
    TEST_ASSERT_EQUAL_STRING("Hex: FF", buffer);

    oversprintf(buffer, "Negative: %CV", -255, 16);
    TEST_ASSERT_EQUAL_STRING("Negative: -FF", buffer);

    oversprintf(buffer, "Octal: %CV", 63, 8);
    TEST_ASSERT_EQUAL_STRING("Octal: 77", buffer);

    oversprintf(buffer, "Big base: %CV", 100, 37);
    TEST_ASSERT_EQUAL_STRING("Big base: 100", buffer);
}

void test_to_lowercase(void) {
    char buffer[256];
    
    oversprintf(buffer, "Result: %to", "ff", 16);
    TEST_ASSERT_EQUAL_STRING("Result: 255", buffer);
    
    oversprintf(buffer, "Empty: %to", "", 10);
    TEST_ASSERT_EQUAL_STRING("Empty: [STR_TO_INT_ERROR]", buffer);
    
    oversprintf(buffer, "Binary: %to", "1010", 2);
    TEST_ASSERT_EQUAL_STRING("Binary: 10", buffer);
    
    oversprintf(buffer, "Invalid: %to", "12g", 16);
    TEST_ASSERT_EQUAL_STRING("Invalid: [STR_TO_INT_ERROR]", buffer);
}

void test_TO_uppercase(void) {
    char buffer[256];
    
    oversprintf(buffer, "Result: %TO", "FF", 16);
    TEST_ASSERT_EQUAL_STRING("Result: 255", buffer);

    oversprintf(buffer, "Max: %TO", "2147483647", 10);
    TEST_ASSERT_EQUAL_STRING("Max: 2147483647", buffer);

    oversprintf(buffer, "Negative: %TO", "-255", 10);
    TEST_ASSERT_EQUAL_STRING("Negative: -255", buffer);
    
    oversprintf(buffer, "Wrong case: %TO", "ff", 16);
    TEST_ASSERT_EQUAL_STRING("Wrong case: [STR_TO_INT_ERROR]", buffer);
}

void test_m_memory_dump(void) {
    char buffer[256];
    
    oversprintf(buffer, "Int: %mi", 10);
    TEST_ASSERT(strlen(buffer) > 5);
    
    oversprintf(buffer, "Zero: %mi", 0);
    TEST_ASSERT(strlen(buffer) >= 8 * sizeof(int));
    
    oversprintf(buffer, "Float: %mf", 3.14f);
    TEST_ASSERT(strlen(buffer) > 5);
    
    oversprintf(buffer, "Invalid: %mx", 10);
    TEST_ASSERT_EQUAL_STRING("Invalid: [MEMORY_DUMP_ERROR]", buffer);
}

void test_multiple_specifiers(void) {
    char buffer[512];
    
    oversprintf(buffer, "Roman: %Ro, Zeck: %Zr, Hex: %CV", 2024, 100, 255);
    TEST_ASSERT(strstr(buffer, "Roman: MMXXIV") != NULL);
    TEST_ASSERT(strstr(buffer, "Zeck: 0010100001") != NULL);
    TEST_ASSERT(strstr(buffer, "Hex: FF") != NULL);
    
    oversprintf(buffer, "Num: %d, Roman: %Ro, Str: %s", 42, 42, "test");
    TEST_ASSERT(strstr(buffer, "Num: 42") != NULL);
    TEST_ASSERT(strstr(buffer, "Roman: XLII") != NULL);
    TEST_ASSERT(strstr(buffer, "Str: test") != NULL);
}

void test_error_cases(void) {
    char buffer[256];
    int result;
    
    result = oversprintf(NULL, "Test %Ro", 10);
    TEST_ASSERT(result < 0);
    
    result = oversprintf(buffer, NULL);
    TEST_ASSERT(result < 0);
}

int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_Ro_roman_numerals);
    RUN_TEST(test_Zr_zeckendorf);
    RUN_TEST(test_Cv_base_lowercase);
    RUN_TEST(test_CV_base_uppercase);
    RUN_TEST(test_to_lowercase);
    RUN_TEST(test_TO_uppercase);
    RUN_TEST(test_m_memory_dump);
    RUN_TEST(test_multiple_specifiers);
    RUN_TEST(test_error_cases);
    
    return UNITY_END();
}