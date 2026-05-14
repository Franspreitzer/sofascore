#ifndef UTILS_H
#define UTILS_H

#include "models.h"

int readInt(const char *prompt, int min, int max);
void readString(const char *prompt, char *buffer, size_t size);
int readYesNo(const char *prompt);
const char *leagueToString(League league);
void clearInputBuffer(void);
int copyFile(const char *srcPath, const char *dstPath);
void printAppError(const char *context);
int validateDateIso(const char *dateText);
int recursiveCountDigits(int value);

#endif
