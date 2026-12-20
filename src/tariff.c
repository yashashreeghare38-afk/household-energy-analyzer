#include "tariff.h"

/* The top end of each slab, and the price per unit inside it. */
static const double upperLimits[SLAB_COUNT] = {SLAB1_LIMIT, SLAB2_LIMIT,
                                               SLAB3_LIMIT, SLAB4_LIMIT};
static const double rates[SLAB_COUNT] = {RATE1, RATE2, RATE3, RATE4};

double slabLowerLimit(int slab)
{
    if (slab <= 0 || slab >= SLAB_COUNT) {
        return 0.0;
    }
    return upperLimits[slab - 1]; /* a slab starts where the previous one ends */
}

double slabUpperLimit(int slab)
{
    if (slab < 0 || slab >= SLAB_COUNT) {
        return 0.0;
    }
    return upperLimits[slab];
}

double slabRate(int slab)
{
    if (slab < 0 || slab >= SLAB_COUNT) {
        return 0.0;
    }
    return rates[slab];
}

double unitsInSlab(double units, int slab)
{
    double lower;
    double upper;

    if (slab < 0 || slab >= SLAB_COUNT) {
        return 0.0;
    }

    lower = slabLowerLimit(slab);
    upper = slabUpperLimit(slab);

    if (units <= lower) {
        return 0.0; /* not enough units to reach this slab */
    }
    if (units >= upper) {
        return upper - lower; /* the whole slab is used */
    }
    return units - lower; /* the slab is only partly used */
}

double calculateEnergyCharge(double units)
{
    double charge = 0.0;
    int slab;

    for (slab = 0; slab < SLAB_COUNT; slab++) {
        charge += unitsInSlab(units, slab) * rates[slab];
    }
    return charge;
}

double calculateTotalBill(double units)
{
    double energyCharge = calculateEnergyCharge(units);
    double duty = energyCharge * DUTY_PERCENT / 100.0;

    return energyCharge + FIXED_CHARGE + duty;
}

const char *usageLevel(double units)
{
    if (units <= LOW_LIMIT) {
        return "Low";
    }
    if (units <= MODERATE_LIMIT) {
        return "Moderate";
    }
    if (units <= HIGH_LIMIT) {
        return "High";
    }
    return "Very high";
}