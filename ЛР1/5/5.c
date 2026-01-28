#include "file_oper.h"
#include "func.h"
#include "validate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void usage() {
    printf("<program name> <flag with n> input.txt output.txt\n");
    printf("<program name> <flag> input.txt\n");
}

void error(const char* message) {
    fprintf(stderr, "Ошибка: %s\n", message);
}

int main(int argc, char *argv[]) {
    if (!validateArgs(argc, argv)) {
        error("неверные аргументы");
        usage();
        return 1;
    }

    const char *flag = argv[1];
    const char *inputFileName = argv[2];
    const char *outputFileName = isNFlag(flag) ? argv[3] : NULL;

    FILE *inputFile = openInputFile(inputFileName);
    if (inputFile == NULL) {
        error("не получается открыть входной файл");
        return 1;
    }

    FILE *outputFile = openOutputFile(outputFileName, inputFileName, flag);
    if (outputFile == NULL) {
        error("не получается открыть выходной файл");
        fclose(inputFile);
        return 1;
    }
    
    processFile(inputFile, outputFile, flag);
    
    closeFiles(inputFile, outputFile);
    return 0;
}