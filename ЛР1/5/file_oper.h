#ifndef FILE_OPER_H
#define FILE_OPER_H

#include <stdio.h>

FILE* openInputFile(const char *filename);
FILE* openOutputFile(const char *filename, const char *inputFilename, const char *flag);
void processFile(FILE *input, FILE *output, const char *flag);
void closeFiles(FILE *input, FILE *output);

#endif