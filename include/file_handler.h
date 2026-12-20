#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "appliance.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Writes the appliances to a text file, one per line:
 *     name,watts,hoursPerDay,quantity
 * Returns RESULT_OK, RESULT_INVALID or RESULT_FILE. */
int saveToFile(const ApplianceList *list, const char *path);

/* Reads a file written by saveToFile. Empty lines and lines starting with #
 * are skipped. The list is replaced only if EVERY line is correct.
 * Returns RESULT_OK, RESULT_INVALID (bad line) or RESULT_FILE (cannot open). */
int loadFromFile(ApplianceList *list, const char *path);

#ifdef __cplusplus
}
#endif

#endif /* FILE_HANDLER_H */