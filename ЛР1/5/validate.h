#ifndef VALIDATE_H
#define VALIDATE_H

#include <stdbool.h>

bool validateArgs(int argc, char *argv[]);
bool validateFlag(const char *flag);
bool isNFlag(const char *flag);
bool validateFilePath(const char *path);

#endif