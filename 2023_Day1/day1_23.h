#pragma once
#include "../readr.h"

int match_regex(const char *string, const char *pattern);
void getNum(char* str, const char *pattern);
int* procData(const readText *data, char *pattern);
char* revString(const char* str);