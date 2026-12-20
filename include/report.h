#ifndef REPORT_H
#define REPORT_H

#include <stdio.h>

#include "appliance.h"

#ifdef __cplusplus
extern "C" {
#endif

/* part as a percentage of total. Returns 0 if total is 0 or less. */
double percentOf(double part, double total);

/* Position of the appliance using the most units, or -1 for an empty list. */
int findTopConsumer(const ApplianceList *list);

/* Prints one line per appliance with its units and share.
 * Returns RESULT_OK, RESULT_EMPTY or RESULT_INVALID. */
int printTable(const ApplianceList *list, FILE *out);

/* Prints total units, usage level, slab-wise bill, top consumer and a saving tip.
 * Returns RESULT_OK, RESULT_EMPTY or RESULT_INVALID. */
int printBill(const ApplianceList *list, FILE *out);

/* Writes the table and the bill to a text file.
 * Returns RESULT_OK, RESULT_EMPTY, RESULT_INVALID or RESULT_FILE. */
int saveReport(const ApplianceList *list, const char *path);

#ifdef __cplusplus
}
#endif

#endif /* REPORT_H */