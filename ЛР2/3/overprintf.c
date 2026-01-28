#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "overprintf.h"

#define MAX_BUFFER_SIZE 1024

int output_string(char **str, FILE *stream, const char *data) {
    size_t len = strlen(data);
    
    if (str && *str) {
        strcpy(*str, data);
        *str += len;
    } else if (stream) {
        fputs(data, stream);
    }
    
    return len;
}

void handle_standard_specifier(char *spec_str, const char **format_ptr) {
    int idx = 0;
    const char *p = *format_ptr;
    spec_str[idx++] = '%';
    
    // Копируем флаги
    while (*p && strchr("-+ #0", *p)) {
        if (idx < 30) spec_str[idx++] = *p;
        p++;
    }
    
    // Копируем ширину
    while (*p && (isdigit((unsigned char)*p) || *p == '*')) {
        if (idx < 30) spec_str[idx++] = *p;
        p++;
    }
    
    // Копируем точность
    if (*p == '.') {
        if (idx < 30) spec_str[idx++] = *p;
        p++;
        
        while (*p && (isdigit((unsigned char)*p) || *p == '*')) {
            if (idx < 30) spec_str[idx++] = *p;
            p++;
        }
    }
    
    // Копируем модификатор длины
    if (*p && strchr("hlLqjzt", *p)) {
        if (idx < 30) spec_str[idx++] = *p;
        p++;
        if (*p && ((spec_str[idx-1] == 'h' && *p == 'h') || 
                   (spec_str[idx-1] == 'l' && *p == 'l'))) {
            if (idx < 30) spec_str[idx++] = *p;
            p++;
        }
    }
    
    // Копируем спецификатор
    if (*p && (isalpha((unsigned char)*p) || *p == '%')) {
        if (idx < 30) spec_str[idx++] = *p;
        p++;
    }
    
    spec_str[idx] = '\0';
    *format_ptr = p;
}

void advance_va_list(const char *spec_str, va_list *args) {
    const char *p = spec_str + 1;
    int star = 0;
    
    while (*(p + 1) != '\0') {
        if (*p == '*')
            star += 1;
        p++;
    }
    
    char spec_char = *p;

    while (star) {
        (void)va_arg(*args, int);
        star--;
    }

    switch (spec_char) {
        case 'd': case 'i': case 'c':
            (void)va_arg(*args, int);
            break;
        case 'u': case 'x': case 'X': case 'o':
            (void)va_arg(*args, unsigned int);
            break;
        case 'f': case 'F': case 'e': case 'E': case 'g': case 'G':
            (void)va_arg(*args, double);
            break;
        case 's': case 'p':
            (void)va_arg(*args, void*);
            break;
        case 'n':
            (void)va_arg(*args, int*);
            break;
    }
}

int overprintf_core(char *str, FILE *stream, const char *format, va_list args) {
    char buffer[MAX_BUFFER_SIZE];
    int total_chars = 0;
    const char *p = format;
    
    char *str_ptr = str;

    while (*p) {
        if (*p != '%') {
            char single_char[2] = { *p, '\0' };
            total_chars += output_string(&str_ptr, stream, single_char);
            p++;
            continue;
        }

        p++; 

        if (*p == 'R' && *(p + 1) == 'o') {
            p += 2;
            int value = va_arg(args, int);
            StatusCode status = intToRoman(value, buffer, sizeof(buffer));
            if (status != SUCCESS) {
                total_chars += output_string(&str_ptr, stream, "[ROMAN_ERROR]");
            } else {
                total_chars += output_string(&str_ptr, stream, buffer);
            }
        } else if (*p == 'Z' && *(p + 1) == 'r') {
            p += 2;
            unsigned int value = va_arg(args, unsigned int);
            StatusCode status = uintToZeckendorf(value, buffer, sizeof(buffer));
            if (status != SUCCESS) {
                total_chars += output_string(&str_ptr, stream, "[ZECKENDORF_ERROR]");
            } else {
                total_chars += output_string(&str_ptr, stream, buffer);
            }
        } else if (*p == 'C' && *(p + 1) == 'v') {
            p += 2;
            int value = va_arg(args, int);
            int base = va_arg(args, int);
            StatusCode status = tenToBase(value, base, buffer, sizeof(buffer), 0);
            if (status != SUCCESS) {
                total_chars += output_string(&str_ptr, stream, "[BASE_CONV_ERROR]");
            } else {
                total_chars += output_string(&str_ptr, stream, buffer);
            }
        } else if (*p == 'C' && *(p + 1) == 'V') {
            p += 2;
            int value = va_arg(args, int);
            int base = va_arg(args, int);
            StatusCode status = tenToBase(value, base, buffer, sizeof(buffer), 1);
            if (status != SUCCESS) {
                total_chars += output_string(&str_ptr, stream, "[BASE_CONV_ERROR]");
            } else {
                total_chars += output_string(&str_ptr, stream, buffer);
            }
        } else if (*p == 't' && *(p + 1) == 'o') {
            p += 2;
            const char *str_value = va_arg(args, const char *);
            int base = va_arg(args, int);
            int result;
            StatusCode status = baseToTen(str_value, base, &result, 0);
            if (status != SUCCESS) {
                total_chars += output_string(&str_ptr, stream, "[STR_TO_INT_ERROR]");
            } else {
                char num_buffer[32];
                snprintf(num_buffer, sizeof(num_buffer), "%d", result);
                total_chars += output_string(&str_ptr, stream, num_buffer);
            }
        } else if (*p == 'T' && *(p + 1) == 'O') {
            p += 2;
            const char *str_value = va_arg(args, const char *);
            int base = va_arg(args, int);
            int result;
            StatusCode status = baseToTen(str_value, base, &result, 1);
            if (status != SUCCESS) {
                total_chars += output_string(&str_ptr, stream, "[STR_TO_INT_ERROR]");
            } else {
                char num_buffer[32];
                snprintf(num_buffer, sizeof(num_buffer), "%d", result);
                total_chars += output_string(&str_ptr, stream, num_buffer);
            }
        } else if (*p == 'm') {
            p++;
            char type = *p++;
            
            StatusCode status;
            switch (type) {
                case 'i': {
                    int value = va_arg(args, int);
                    status = memory_dump((const unsigned char*)&value, 'i', buffer, sizeof(buffer));
                    break;
                }
                case 'u': {
                    unsigned int value = va_arg(args, unsigned int);
                    status = memory_dump((const unsigned char*)&value, 'u', buffer, sizeof(buffer));
                    break;
                }
                case 'f': {
                    float value = (float)va_arg(args, double);
                    status = memory_dump((const unsigned char*)&value, 'f', buffer, sizeof(buffer));
                    break;
                }
                case 'd': {
                    double value = va_arg(args, double);
                    status = memory_dump((const unsigned char*)&value, 'd', buffer, sizeof(buffer));
                    break;
                }
                default:
                    status = ERROR_UNKNOWN_MEMORY_TYPE;
                    break;
            }
            
            if (status != SUCCESS) {
                total_chars += output_string(&str_ptr, stream, "[MEMORY_DUMP_ERROR]");
            } else {
                total_chars += output_string(&str_ptr, stream, buffer);
            }
        } else {
            char spec_str[32] = "%";
            char temp_buf[1024] = "\0";
            int spec_idx = 1;
            const char *original_p = p;
            
            handle_standard_specifier(spec_str, &p);
            
            if (strlen(spec_str) > 1) {
                va_list args_copy;
                va_copy(args_copy, args);
                int len = vsnprintf(temp_buf, sizeof(temp_buf), spec_str, args_copy);
                va_end(args_copy);
                advance_va_list(spec_str, &args);
                total_chars += output_string(&str_ptr, stream, temp_buf);
            } else {
                p = original_p;
                if (*p) {
                    char percent_and_char[3] = { '%', *p, '\0' };
                    total_chars += output_string(&str_ptr, stream, percent_and_char);
                    p++;
                }
            }
        }
    }

    if (str_ptr) *str_ptr = '\0';
    return total_chars;
}

int overfprintf(FILE *stream, const char *format, ...) {
    if (!stream || !format) return -1;
    va_list args;
    va_start(args, format);
    int result = overprintf_core(NULL, stream, format, args);
    va_end(args);
    return result;
}

int oversprintf(char *str, const char *format, ...) {
    if (!str || !format) return -1;
    va_list args;
    va_start(args, format);
    int result = overprintf_core(str, NULL, format, args);
    va_end(args);
    return result;
}