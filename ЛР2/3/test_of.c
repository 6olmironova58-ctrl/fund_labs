#include "unity.h"
#include "overprintf.h"
#include "func.h"
#include <stdio.h>
#include <string.h>

static const char* test_filename = "test_output.txt";

void setUp(void) {
}

void tearDown(void) {
    remove(test_filename);
}

void assert_file(const char* expected) {
    FILE* file = fopen(test_filename, "r");
    TEST_ASSERT_NOT_NULL(file);
    
    char buffer[256];
    size_t bytes_read = fread(buffer, 1, sizeof(buffer) - 1, file);
    buffer[bytes_read] = '\0';
    fclose(file);
    
    TEST_ASSERT_EQUAL_STRING(expected, buffer);
}

void test_Ro_roman_numerals(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Number: %Ro", 1994);
    fclose(file);
    assert_file("Number: MCMXCIV");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Max: %Ro", 3999);
    fclose(file);
    assert_file("Max: MMMCMXCIX");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Min: %Ro", 1);
    fclose(file);
    assert_file("Min: I");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Error: %Ro", 0);
    fclose(file);
    assert_file("Error: [ROMAN_ERROR]");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Test: %Ro", 42);
    fclose(file);
    assert_file("Test: XLII");
    
    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "1994 -> %Ro", 1994);
    fclose(file);
    assert_file("1994 -> MCMXCIV");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "3999 -> %Ro", 3999);
    fclose(file);
    assert_file("3999 -> MMMCMXCIX");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "1 -> %Ro", 1);
    fclose(file);
    assert_file("1 -> I");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "0 -> %Ro", 0);
    fclose(file);
    assert_file("0 -> [ROMAN_ERROR]");
}

void test_Zr_zeckendorf(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Zeck: %Zr", 10);
    fclose(file);
    assert_file("Zeck: 01001");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Zero: %Zr", 0);
    fclose(file);
    assert_file("Zero: 0");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Big: %Zr", 100);
    fclose(file);
    assert_file("Big: 0010100001");
    
    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "10 -> %Zr", 10);
    fclose(file);
    assert_file("10 -> 01001");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "0 -> %Zr", 0);
    fclose(file);
    assert_file("0 -> 0");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "100 -> %Zr", 100);
    fclose(file);
    assert_file("100 -> 0010100001");
    
    // Тест 4: Ошибка - переполнение буфера
    char small_buffer[5];
    int result = oversprintf(small_buffer, "%Zr", 100);
    TEST_ASSERT(result > 0);
}

void test_Cv_base_lowercase(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Binary: %Cv", 10, 2);
    fclose(file);
    assert_file("Binary: 1010");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Zero: %Cv", 0, 16);
    fclose(file);
    assert_file("Zero: 0");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Hex: %Cv", 255, 16);
    fclose(file);
    assert_file("Hex: ff");
    
    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "10 in base 2 -> %Cv", 10, 2);
    fclose(file);
    assert_file("10 in base 2 -> 1010");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "0 in base 16 -> %Cv", 0, 16);
    fclose(file);
    assert_file("0 in base 16 -> 0");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "255 in base 16 -> %Cv", 255, 16);
    fclose(file);
    assert_file("255 in base 16 -> ff");
    
    // Тест 4: Ошибка - неверное основание
    file = fopen(test_filename, "w");
    overfprintf(file, "Small base: %Cv", 10, 1);
    fclose(file);
    assert_file("Small base: 10");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "10 in base 1 -> %Cv", 10, 1);
    fclose(file);
    assert_file("10 in base 1 -> 10");
}

void test_CV_base_uppercase(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Hex: %CV", 255, 16);
    fclose(file);
    assert_file("Hex: FF");

    file = fopen(test_filename, "w");
    overfprintf(file, "Negative: %CV", -255, 16);
    fclose(file);
    assert_file("Negative: -FF");

    file = fopen(test_filename, "w");
    overfprintf(file, "Octal: %CV", 63, 8);
    fclose(file);
    assert_file("Octal: 77");

    file = fopen(test_filename, "w");
    overfprintf(file, "Big base: %CV", 100, 37);
    fclose(file);
    assert_file("Big base: 100");

    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "255 in base 16 -> %CV", 255, 16);
    fclose(file);
    assert_file("255 in base 16 -> FF");

    file = fopen(test_filename, "w");
    overfprintf(file, "-255 in base 16 -> %CV", -255, 16);
    fclose(file);
    assert_file("-255 in base 16 -> -FF");

    file = fopen(test_filename, "w");
    overfprintf(file, "63 in base 8 -> %CV", 63, 8);
    fclose(file);
    assert_file("63 in base 8 -> 77");

    file = fopen(test_filename, "w");
    overfprintf(file, "100 in base 37 -> %CV", 100, 37);
    fclose(file);
    assert_file("100 in base 37 -> 100");
}

void test_to_lowercase(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Result: %to", "ff", 16);
    fclose(file);
    assert_file("Result: 255");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Empty: %to", "", 10);
    fclose(file);
    assert_file("Empty: [STR_TO_INT_ERROR]");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Binary: %to", "1010", 2);
    fclose(file);
    assert_file("Binary: 10");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Invalid: %to", "12g", 16);
    fclose(file);
    assert_file("Invalid: [STR_TO_INT_ERROR]");

    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "\"ff\" from base 16 -> %to", "ff", 16);
    fclose(file);
    assert_file("\"ff\" from base 16 -> 255");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "\"\" from base 10 -> %to", "", 10);
    fclose(file);
    assert_file("\"\" from base 10 -> [STR_TO_INT_ERROR]");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "\"1010\" from base 2 -> %to", "1010", 2);
    fclose(file);
    assert_file("\"1010\" from base 2 -> 10");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "\"12g\" from base 16 -> %to", "12g", 16);
    fclose(file);
    assert_file("\"12g\" from base 16 -> [STR_TO_INT_ERROR]");
}

void test_TO_uppercase(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Result: %TO", "FF", 16);
    fclose(file);
    assert_file("Result: 255");

    file = fopen(test_filename, "w");
    overfprintf(file, "Max: %TO", "2147483647", 10);
    fclose(file);
    assert_file("Max: 2147483647");

    file = fopen(test_filename, "w");
    overfprintf(file, "Negative: %TO", "-255", 10);
    fclose(file);
    assert_file("Negative: -255");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Wrong case: %TO", "ff", 16);
    fclose(file);
    assert_file("Wrong case: [STR_TO_INT_ERROR]");

    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "\"FF\" from base 16 -> %TO", "FF", 16);
    fclose(file);
    assert_file("\"FF\" from base 16 -> 255");

    file = fopen(test_filename, "w");
    overfprintf(file, "\"2147483647\" from base 10 -> %TO", "2147483647", 10);
    fclose(file);
    assert_file("\"2147483647\" from base 10 -> 2147483647");

    file = fopen(test_filename, "w");
    overfprintf(file, "\"-255\" from base 10 -> %TO", "-255", 10);
    fclose(file);
    assert_file("\"-255\" from base 10 -> -255");
    
    file = fopen(test_filename, "w");
    overfprintf(file, "\"ff\" from base 16 -> %TO", "ff", 16);
    fclose(file);
    assert_file("\"ff\" from base 16 -> [STR_TO_INT_ERROR]");
}

void test_m_memory_dump(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Int: %mi", 10);
    fclose(file);
    
    file = fopen(test_filename, "r");
    char buffer[256];
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strlen(buffer) > 5);
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Zero: %mi", 0);
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strlen(buffer) >= 8 * sizeof(int));
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Float: %mf", 3.14f);
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strlen(buffer) > 5);
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Invalid: %mx", 10);
    fclose(file);
    assert_file("Invalid: [MEMORY_DUMP_ERROR]");

    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "int 10 -> %mi", 10);
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strlen(buffer) > 5);
    
    file = fopen(test_filename, "w");
    overfprintf(file, "int 0 -> %mi", 0);
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strlen(buffer) >= 8 * sizeof(int));
    
    file = fopen(test_filename, "w");
    overfprintf(file, "float 3.14 -> %mf", 3.14f);
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strlen(buffer) > 5);
    
    file = fopen(test_filename, "w");
    overfprintf(file, "invalid type -> %mx", 10);
    fclose(file);
    assert_file("invalid type -> [MEMORY_DUMP_ERROR]");
}

void test_multiple_specifiers(void) {
    FILE* file = fopen(test_filename, "w");
    TEST_ASSERT_NOT_NULL(file);
    overfprintf(file, "Roman: %Ro, Zeck: %Zr, Hex: %CV", 2024, 100, 255, 16);
    fclose(file);
    
    file = fopen(test_filename, "r");
    char buffer[512];
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strstr(buffer, "Roman: MMXXIV") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Zeck: 0010100001") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Hex: FF") != NULL);
    
    file = fopen(test_filename, "w");
    overfprintf(file, "Num: %d, Roman: %Ro, Str: %s", 42, 42, "test");
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strstr(buffer, "Num: 42") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Roman: XLII") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Str: test") != NULL);

    // Additional tests from tests_os.c
    file = fopen(test_filename, "w");
    overfprintf(file, "Roman: %Ro, Zeck: %Zr, Hex: %CV", 2024, 100, 255, 16);
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strstr(buffer, "Roman: MMXXIV") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Zeck: 0010100001") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Hex: FF") != NULL);

    // Test mixed specifiers
    file = fopen(test_filename, "w");
    overfprintf(file, "Roman:%Ro, Rest:%.*f, Str:%s", 66, 2, 3.14159, "f");
    fclose(file);
    
    file = fopen(test_filename, "r");
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    TEST_ASSERT_TRUE(strstr(buffer, "Roman:LXVI") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Rest:3.14") != NULL);
    TEST_ASSERT_TRUE(strstr(buffer, "Str:f") != NULL);
}

void test_stdout_stderr(void) {
    int result = overfprintf(stdout, "Stdout test: %Ro\n", 99);
    TEST_ASSERT_TRUE(result > 0);
    
    result = overfprintf(stderr, "Stderr test: %Zr\n", 20);
    TEST_ASSERT_TRUE(result > 0);

    // Additional test from tests_os.c
    char buffer[256];
    result = oversprintf(buffer, "Stdout equivalent: %Ro", 99);
    TEST_ASSERT_TRUE(result > 0);
    TEST_ASSERT_TRUE(strstr(buffer, "Stdout equivalent: XCIX") != NULL);
}

void test_error_cases(void) {
    int result;
    
    result = overfprintf(NULL, "Test %Ro", 10);
    TEST_ASSERT(result < 0);
    
    FILE* file = fopen(test_filename, "w");
    result = overfprintf(file, NULL);
    fclose(file);
    TEST_ASSERT(result < 0);

    // Additional tests from tests_os.c
    result = oversprintf(NULL, "Test %Ro", 10);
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
    RUN_TEST(test_stdout_stderr);
    RUN_TEST(test_error_cases);
    
    return UNITY_END();
}