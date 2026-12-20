#ifndef APPLIANCE_H
#define APPLIANCE_H

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One appliance, for example "Ceiling Fan", 75 W, 10 hours a day, 4 pieces. */
typedef struct {
    char name[NAME_SIZE];
    double watts;
    double hoursPerDay;
    int quantity;
} Appliance;

/* All appliances. Only items[0] to items[count - 1] are in use. */
typedef struct {
    Appliance items[MAX_APPLIANCES];
    int count;
} ApplianceList;

/* Makes the list empty. */
void initList(ApplianceList *list);

/* Position of the appliance with this name (capital letters do not matter),
 * or -1 if it is not in the list. */
int findAppliance(const ApplianceList *list, const char *name);

/* Adds an appliance after checking every value.
 * Returns RESULT_OK, RESULT_INVALID, RESULT_FULL or RESULT_DUPLICATE. */
int addAppliance(ApplianceList *list, const char *name, double watts,
                 double hoursPerDay, int quantity);

/* Removes an appliance by name.
 * Returns RESULT_OK, RESULT_INVALID or RESULT_NOT_FOUND. */
int removeAppliance(ApplianceList *list, const char *name);

/* Units (kWh) used in one month by one appliance entry. */
double monthlyKwh(const Appliance *appliance);

/* Units (kWh) used in one month by all appliances together. */
double totalKwh(const ApplianceList *list);

/* Puts the appliance using the most units first. */
void sortByKwh(ApplianceList *list);

#ifdef __cplusplus
}
#endif

#endif /* APPLIANCE_H */