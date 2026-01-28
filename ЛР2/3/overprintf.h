#ifndef OVERPRINTF_H
#define OVERPRINTF_H

#include <stdio.h>
#include "func.h"
int output_string(char **str, FILE *stream, const char *data);
void handle_standard_specifier(char *spec_str, const char **format_ptr);
void advance_va_list(const char *spec_str, va_list *args);
int overprintf_core(char *str, FILE *stream, const char *format, va_list args);
int overfprintf(FILE *stream, const char *format, ...);
int oversprintf(char *str, const char *format, ...);

#endif