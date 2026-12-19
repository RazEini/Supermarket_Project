#pragma once

#define MAX_STR_LEN 255
#define strdup myStrDup

char* myGets(char* buffer, int size);

char* createDynStr(const char* msg);

char* myStrDup(const char* str);

int readIntValue(const char* prompt, int* value);
int readFloatValue(const char* prompt, float* value);
float getPositiveFloat(const char* msg);
int getPositiveInt(const char* msg);

