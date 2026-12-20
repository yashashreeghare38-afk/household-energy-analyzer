#ifndef TARIFF_H
#define TARIFF_H

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Slabs are numbered 0 to SLAB_COUNT - 1. With the default rates:
 * slab 0 = first 100 units, slab 1 = 100-200, slab 2 = 200-400, slab 3 = above. */
double slabLowerLimit(int slab);
double slabUpperLimit(int slab);
double slabRate(int slab);

/* How many of the given units fall inside one slab. */
double unitsInSlab(double units, int slab);

/* Charge for the units only (no fixed charge, no duty). */
double calculateEnergyCharge(double units);

/* Final bill = energy charge + fixed charge + duty. Negative units count as 0. */
double calculateTotalBill(double units);

/* "Low", "Moderate", "High" or "Very high". */
const char *usageLevel(double units);

#ifdef __cplusplus
}
#endif

#endif /* TARIFF_H */