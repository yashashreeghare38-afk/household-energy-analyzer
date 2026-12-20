#include "report.h"

#include "tariff.h"

double percentOf(double part, double total)
{
    if (total <= 0) {
        return 0.0; /* avoids dividing by zero */
    }
    return part / total * 100.0;
}

int findTopConsumer(const ApplianceList *list)
{
    int top = 0;
    int i;

    if (list == NULL || list->count == 0) {
        return -1;
    }

    for (i = 1; i < list->count; i++) {
        if (monthlyKwh(&list->items[i]) > monthlyKwh(&list->items[top])) {
            top = i;
        }
    }
    return top;
}

int printTable(const ApplianceList *list, FILE *out)
{
    double total;
    double kwh;
    int i;

    if (list == NULL || out == NULL) {
        return RESULT_INVALID;
    }
    if (list->count == 0) {
        return RESULT_EMPTY;
    }

    total = totalKwh(list);
    fprintf(out, "%-3s %-20s %8s %8s %4s %10s %7s\n", "No", "Appliance", "Watts",
            "Hrs/day", "Qty", "kWh/month", "Share");

    for (i = 0; i < list->count; i++) {
        kwh = monthlyKwh(&list->items[i]);
        fprintf(out, "%-3d %-20s %8.1f %8.1f %4d %10.2f %6.1f%%\n", i + 1,
                list->items[i].name, list->items[i].watts,
                list->items[i].hoursPerDay, list->items[i].quantity, kwh,
                percentOf(kwh, total));
    }
    return RESULT_OK;
}

int printBill(const ApplianceList *list, FILE *out)
{
    double units;
    double energyCharge;
    double topKwh;
    double billAfterSaving;
    char label[32];
    int top;
    int slab;

    if (list == NULL || out == NULL) {
        return RESULT_INVALID;
    }
    if (list->count == 0) {
        return RESULT_EMPTY;
    }

    units = totalKwh(list);
    energyCharge = calculateEnergyCharge(units);

    fprintf(out, "Monthly consumption : %.2f kWh (%d-day month)\n", units,
            DAYS_PER_MONTH);
    fprintf(out, "Usage level         : %s\n\n", usageLevel(units));

    /* One line for each slab. */
    fprintf(out, "%-18s %9s %8s %10s\n", "Slab (units)", "Units", "Rate",
            "Charge");
    for (slab = 0; slab < SLAB_COUNT; slab++) {
        if (slab == SLAB_COUNT - 1) {
            snprintf(label, sizeof(label), "above %.0f", slabLowerLimit(slab));
        } else {
            snprintf(label, sizeof(label), "%.0f - %.0f", slabLowerLimit(slab),
                     slabUpperLimit(slab));
        }
        fprintf(out, "%-18s %9.2f %8.2f %10.2f\n", label,
                unitsInSlab(units, slab), slabRate(slab),
                unitsInSlab(units, slab) * slabRate(slab));
    }

    fprintf(out, "\nEnergy charge       : Rs %9.2f\n", energyCharge);
    fprintf(out, "Fixed charge        : Rs %9.2f\n", FIXED_CHARGE);
    fprintf(out, "Electricity duty    : Rs %9.2f (%.1f%%)\n",
            energyCharge * DUTY_PERCENT / 100.0, DUTY_PERCENT);
    fprintf(out, "Estimated bill      : Rs %9.2f\n\n", calculateTotalBill(units));

    /* Which appliance costs the most, and what could we save? */
    top = findTopConsumer(list);
    topKwh = monthlyKwh(&list->items[top]);
    fprintf(out, "Top consumer        : %s (%.2f kWh, %.1f%% of total)\n",
            list->items[top].name, topKwh, percentOf(topKwh, units));

    billAfterSaving = calculateTotalBill(units - topKwh * SAVING_PERCENT / 100.0);
    fprintf(out,
            "Saving tip          : using %s %.0f%% less would save about Rs %.2f\n",
            list->items[top].name, SAVING_PERCENT,
            calculateTotalBill(units) - billAfterSaving);
    return RESULT_OK;
}

int saveReport(const ApplianceList *list, const char *path)
{
    FILE *file;
    int result;
    int writeFailed;

    if (list == NULL || path == NULL) {
        return RESULT_INVALID;
    }
    if (list->count == 0) {
        return RESULT_EMPTY;
    }

    file = fopen(path, "w");
    if (file == NULL) {
        return RESULT_FILE;
    }

    printTable(list, file);
    fprintf(file, "\n");
    result = printBill(list, file);

    writeFailed = ferror(file);
    if (fclose(file) != 0 || writeFailed) {
        return RESULT_FILE;
    }
    return result;
}