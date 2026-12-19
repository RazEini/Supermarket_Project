#pragma once

#define MAX_STR_LEN 255

char* myGets(char* buffer, int size);

char* createDynStr(const char* msg);

char* myStrDup(const char* str);

int readIntValue(const char* prompt, int* value);
int readFloatValue(const char* prompt, float* value);
int getIntInRange(const char* prompt, int minimum, int maximum, int* value);
