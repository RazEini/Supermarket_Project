#pragma once

#define MIN_YEAR 2026
#define MAX_YEAR 2040

typedef struct
{
    int day;
    int month;
    int year;

}Date;

int initDate(Date* pDate);
int isValidDate(int day, int month, int year);
int inputDate(Date* pDate, const char* prompt);
void printDate(const Date* pDate);
