#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include "General.h"

static void skipRestOfLine(int ch) {
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
}

static void stripLineEnd(char* buffer) {
    size_t length = strlen(buffer);

    if (length && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    }
    if (length && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }
}

/* Returns 1 if the line did not fit in the buffer (the rest of it is discarded). */
static int lineWasTruncated(const char* buffer) {
    size_t length = strlen(buffer);
    int ch;

    if ((length && buffer[length - 1] == '\n') || feof(stdin)) return 0;
    ch = getchar();
    if (ch == '\r') {
        ch = getchar();
    }
    if (ch == '\n' || ch == EOF) return 0;
    skipRestOfLine(ch);
    return 1;
}

char* myGets(char* buffer, int size) {
    if (!buffer || size < 2 || !fgets(buffer, size, stdin)) {
        return NULL;
    }
    if (lineWasTruncated(buffer)) {
        return NULL;
    }
    stripLineEnd(buffer);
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

int getIntInRange(const char* prompt, int minimum, int maximum, int* value) {
    while (1) {
        if (!readIntValue(prompt, value)) {
            if (feof(stdin)) return 0;
            puts("Invalid input. Try again.");
            continue;
        }
        if (*value >= minimum && *value <= maximum) return 1;
        printf("Enter a value between %d and %d.\n", minimum, maximum);
    }
}
