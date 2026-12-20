#include "validation.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"

/* Returns 1 if only spaces, tabs or a newline are left in the text. */
static int onlySpaceLeft(const char *text)
{
    while (*text == ' ' || *text == '\t' || *text == '\n' || *text == '\r') {
        text++;
    }
    return *text == '\0';
}

int isValidName(const char *name)
{
    int length;
    int i;
    int hasVisibleCharacter = 0;

    if (name == NULL) {
        return 0;
    }

    length = (int)strlen(name);
    if (length == 0 || length >= NAME_SIZE) {
        return 0;
    }

    for (i = 0; i < length; i++) {
        if (name[i] == ',') {
            return 0; /* a comma would break our data file */
        }
        if (name[i] != ' ') {
            hasVisibleCharacter = 1;
        }
    }
    return hasVisibleCharacter; /* a name of only spaces is not allowed */
}

int isValidPower(double watts)
{
    return watts > 0 && watts <= MAX_POWER;
}

int isValidHours(double hours)
{
    return hours > 0 && hours <= MAX_HOURS;
}

int isValidQuantity(int quantity)
{
    return quantity >= MIN_QUANTITY && quantity <= MAX_QUANTITY;
}

int toDouble(const char *text, double *result)
{
    char *end;
    double value;

    if (text == NULL || result == NULL) {
        return 0;
    }

    value = strtod(text, &end);
    if (end == text || !onlySpaceLeft(end)) {
        return 0; /* nothing was read, or extra characters follow */
    }

    *result = value;
    return 1;
}

int toInt(const char *text, int *result)
{
    char *end;
    long value;

    if (text == NULL || result == NULL) {
        return 0;
    }

    value = strtol(text, &end, 10);
    if (end == text || !onlySpaceLeft(end)) {
        return 0;
    }
    if (value > INT_MAX || value < INT_MIN) {
        return 0;
    }

    *result = (int)value;
    return 1;
}