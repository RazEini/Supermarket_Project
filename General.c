#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include "General.h"

char* myGets(char* buffer, int size) {
    size_t length;
    int ch;

    if (!buffer || size < 2 || !fgets(buffer, size, stdin)) {
        return NULL;
    }

    length = strlen(buffer);
    if (length && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    }
    else if (!feof(stdin)) {
        ch = getchar();
        if (ch == '\r') {
            ch = getchar();
            if (ch == '\n' || ch == EOF) {
                return buffer;
            }
        }
        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF) {
                ch = getchar();
            }
            return NULL;
        }
    }

    if (length && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }
    return buffer;
}

char* createDynStr(const char* msg) {
    char buffer[MAX_STR_LEN];

    while (1) {
        printf("Enter %s: ", msg);
        fflush(stdout);
        if (myGets(buffer, sizeof(buffer))) return myStrDup(buffer);
        if (feof(stdin)) return NULL;
        puts("Input is too long. Try again.");
    }
}

char* myStrDup(const char* str) {
    size_t length;
    char* copy;

    if (!str) {
        return NULL;
    }
    length = strlen(str) + 1;
    copy = (char*)malloc(length);
    if (copy) {
        memcpy(copy, str, length);
    }
    return copy;
}

int readIntValue(const char* prompt, int* value) {
    char buffer[MAX_STR_LEN];
    char* end;
    long parsed;

    printf("%s", prompt);
    fflush(stdout);
    if (!value || !myGets(buffer, sizeof(buffer))) return 0;
    errno = 0;
    parsed = strtol(buffer, &end, 10);
    if (end == buffer) {
        return 0;
    }
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end || errno == ERANGE || parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int readFloatValue(const char* prompt, float* value) {
    char buffer[MAX_STR_LEN];
    char* end;
    float parsed;

    printf("%s", prompt);
    fflush(stdout);
    if (!value || !myGets(buffer, sizeof(buffer))) return 0;
    errno = 0;
    parsed = strtof(buffer, &end);
    if (end == buffer) {
        return 0;
    }
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end || errno == ERANGE || !isfinite(parsed)) {
        return 0;
    }
    *value = parsed;
    return 1;
}

float getPositiveFloat(const char* msg) {
    float value;

    while (1) {
        if (readFloatValue(msg, &value) && value > 0) return value;
        if (feof(stdin)) return 0;
        puts("Enter a valid number greater than zero.");
    }
}

int getPositiveInt(const char* msg) {
    int value;

    while (1) {
        if (readIntValue(msg, &value) && value > 0) return value;
        if (feof(stdin)) return 0;
        puts("Enter a valid integer greater than zero.");
    }
}
