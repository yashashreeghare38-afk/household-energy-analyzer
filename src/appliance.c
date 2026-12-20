#include "appliance.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "validation.h"

/* Returns 1 if both names are the same, ignoring capital letters. */
static int sameName(const char *first, const char *second)
{
    while (*first != '\0' && *second != '\0') {
        if (tolower((unsigned char)*first) != tolower((unsigned char)*second)) {
            return 0;
        }
        first++;
        second++;
    }
    return *first == *second; /* both strings must end together */
}

void initList(ApplianceList *list)
{
    if (list != NULL) {
        list->count = 0;
    }
}

int findAppliance(const ApplianceList *list, const char *name)
{
    int i;

    if (list == NULL || name == NULL) {
        return -1;
    }

    for (i = 0; i < list->count; i++) {
        if (sameName(list->items[i].name, name)) {
            return i;
        }
    }
    return -1;
}

int addAppliance(ApplianceList *list, const char *name, double watts,
                 double hoursPerDay, int quantity)
{
    Appliance *newItem;

    if (list == NULL || !isValidName(name) || !isValidPower(watts) ||
        !isValidHours(hoursPerDay) || !isValidQuantity(quantity)) {
        return RESULT_INVALID;
    }
    if (list->count >= MAX_APPLIANCES) {
        return RESULT_FULL;
    }
    if (findAppliance(list, name) != -1) {
        return RESULT_DUPLICATE;
    }

    newItem = &list->items[list->count];
    snprintf(newItem->name, NAME_SIZE, "%s", name);
    newItem->watts = watts;
    newItem->hoursPerDay = hoursPerDay;
    newItem->quantity = quantity;
    list->count++;
    return RESULT_OK;
}

int removeAppliance(ApplianceList *list, const char *name)
{
    int position;
    int i;

    if (list == NULL || name == NULL) {
        return RESULT_INVALID;
    }

    position = findAppliance(list, name);
    if (position == -1) {
        return RESULT_NOT_FOUND;
    }

    /* Move every later appliance one place to the left. */
    for (i = position; i < list->count - 1; i++) {
        list->items[i] = list->items[i + 1];
    }
    list->count--;
    return RESULT_OK;
}

double monthlyKwh(const Appliance *appliance)
{
    if (appliance == NULL) {
        return 0.0;
    }
    /* watts x pieces x hours x days gives watt-hours; divide by 1000 for kWh */
    return appliance->watts * appliance->quantity * appliance->hoursPerDay *
           DAYS_PER_MONTH / 1000.0;
}

double totalKwh(const ApplianceList *list)
{
    double total = 0.0;
    int i;

    if (list == NULL) {
        return 0.0;
    }
    for (i = 0; i < list->count; i++) {
        total += monthlyKwh(&list->items[i]);
    }
    return total;
}

void sortByKwh(ApplianceList *list)
{
    int round;
    int i;
    Appliance temp;

    if (list == NULL) {
        return;
    }

    /* Bubble sort: keep swapping neighbours that are in the wrong order. */
    for (round = 0; round < list->count - 1; round++) {
        for (i = 0; i < list->count - 1 - round; i++) {
            if (monthlyKwh(&list->items[i]) < monthlyKwh(&list->items[i + 1])) {
                temp = list->items[i];
                list->items[i] = list->items[i + 1];
                list->items[i + 1] = temp;
            }
        }
    }
}