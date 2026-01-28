#include "file_oper.h"
#include "func.h"
#include "validate.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

FILE* openInputFile(const char *filename) {
    if (filename == NULL) 
        return NULL;
    return fopen(filename, "r");
}

FILE* openOutputFile(const char *filename, const char *inputFilename, const char *flag) {
    if (inputFilename == NULL) 
        return NULL;
    
    char outputFilename[256];
    
    if (isNFlag(flag) && filename != NULL) {
        return fopen(filename, "a");
    } else {
        const char *lastSlash = strrchr(inputFilename, '/');
        const char *lastBackslash = strrchr(inputFilename, '\\');
        const char *filenameStart = inputFilename;
        
        if (lastSlash != NULL && lastSlash > filenameStart) {
            filenameStart = lastSlash + 1;
        }
        if (lastBackslash != NULL && lastBackslash > filenameStart) {
            filenameStart = lastBackslash + 1;
        }
        
        snprintf(outputFilename, sizeof(outputFilename), "out_%s", filenameStart);
        return fopen(outputFilename, "w");
    }
}

void processFile(FILE *input, FILE *output, const char *flag) {
    if (input == NULL || output == NULL || flag == NULL) 
        return;
    
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    
    char operation = flag[strlen(flag) - 1];

    while ((read = getline(&line, &len, input)) != -1) {
        if (read > 0 && line[read - 1] == '\n') {
            line[read - 1] = '\0';
            read--;
        }
        
        switch (operation) {
            case 'd': {
                char *result = removeDigits(line);
                if (result != NULL) {
                    fprintf(output, "%s\n", result);
                    free(result);
                }
                break;
            }
            case 'i': {
                int count = countLatin(line);
                fprintf(output, "%d\n", count);
                break;
            }
            case 's': {
                int count = countSpecialC(line);
                fprintf(output, "%d\n", count);
                break;
            }
            case 'a': {
                char *result = replaceNoSixteen(line);
                if (result != NULL) {
                    fprintf(output, "%s\n", result);
                    free(result);
                }
                break;
            }
        }
    }
    
    free(line);
}

void closeFiles(FILE *input, FILE *output) {
    if (input != NULL) 
        fclose(input);
    if (output != NULL) 
        fclose(output);
}