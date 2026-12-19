#pragma once

#define MAX_STR_LEN 255
#define YES_NO_BUF_SIZE 16
/* extra chars for joining names: " - " (3) plus the terminating '\0' (1) */
#define NAME_JOIN_EXTRA 4

char* myGets(char* buffer, int size);

char* createDynStr(const char* msg);

char* myStrDup(const char* str);

int readIntValue(const char* prompt, int* value);
int readFloatValue(const char* prompt, float* value);
int getIntInRange(const char* prompt, int minimum, int maximum, int* value);
