#ifndef VALIDATION_H
#define VALIDATION_H

/* The "extern C" lines let the C++ test files use this C header. */
#ifdef __cplusplus
extern "C" {
#endif

/* The is... functions return 1 if the value is acceptable, otherwise 0. */
int isValidName(const char *name);
int isValidPower(double watts);
int isValidHours(double hours);
int isValidQuantity(int quantity);

/* Convert typed text to a number. Return 1 on success, 0 if the text is not
 * a clean number (for example "abc", "" or "12abc"). On failure *result is
 * not changed. */
int toDouble(const char *text, double *result);
int toInt(const char *text, int *result);

#ifdef __cplusplus
}
#endif

#endif /* VALIDATION_H */