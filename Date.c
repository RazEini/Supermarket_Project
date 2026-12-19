#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "Date.h"
#include "General.h"

int initDate(Date* pDate) {
    if (!pDate) {
        return 0;
    }

    pDate->day = 0;
    pDate->month = 0;
    pDate->year = 0;

    return 1;
}

int isValidDate(int day, int month, int year) {
    static const int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (month < 1 || month > 12 || year < MIN_YEAR || year > MAX_YEAR) {
        return 0;
    }
    return day >= 1 && day <= daysInMonth[month - 1];
}

static int hasEightDigits(const char* text) {
    if (strlen(text) != 8) return 0;
    for (int i = 0; i < 8; i++) {
        if (!isdigit((unsigned char)text[i])) return 0;
    }
    return 1;
}

static int parseDateString(const char* text, Date* pDate) {
    int day, month, year;

    if (!hasEightDigits(text)) return 0;
    day = (text[0] - '0') * 10 + text[1] - '0';
    month = (text[2] - '0') * 10 + text[3] - '0';
    year = (text[4] - '0') * 1000 + (text[5] - '0') * 100 +
        (text[6] - '0') * 10 + text[7] - '0';
    if (!isValidDate(day, month, year)) return 0;
    pDate->day = day;
    pDate->month = month;
    pDate->year = year;
    return 1;
}

int inputDate(Date* pDate, const char* prompt) {
    char input[MAX_STR_LEN];

    if (!pDate || !prompt) {
        return 0;
    }
    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        if (!myGets(input, sizeof(input))) {
            puts("Invalid or overlong date. Try again.");
            if (feof(stdin)) return 0;
            continue;
        }
        if (parseDateString(input, pDate)) {
            return 1;
        }
        printf("Invalid date. Enter 8 digits for a valid date from %d to %d.\n", MIN_YEAR, MAX_YEAR);
    }
}

void printDate(const Date* pDate) {
    if (!pDate) {
        printf("Invalid date\n");
        return;
    }
    printf("%02d/%02d/%04d\n", pDate->day, pDate->month, pDate->year);
}