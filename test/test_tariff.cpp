#include <gtest/gtest.h>

#include <string>

extern "C" {
#include "tariff.h"
}

TEST(UnitsInSlab, SplitsUnitsAcrossSlabs)
{
    /* 250 units = 100 in slab 0, 100 in slab 1, 50 in slab 2, 0 in slab 3 */
    EXPECT_NEAR(100.0, unitsInSlab(250.0, 0), 1e-9);
    EXPECT_NEAR(100.0, unitsInSlab(250.0, 1), 1e-9);
    EXPECT_NEAR(50.0, unitsInSlab(250.0, 2), 1e-9);
    EXPECT_NEAR(0.0, unitsInSlab(250.0, 3), 1e-9);
}

TEST(UnitsInSlab, WrongSlabNumberGivesZero)
{
    EXPECT_DOUBLE_EQ(0.0, unitsInSlab(250.0, -1));
    EXPECT_DOUBLE_EQ(0.0, unitsInSlab(250.0, SLAB_COUNT));
}

TEST(CalculateEnergyCharge, ZeroUnitsCostNothing)
{
    EXPECT_DOUBLE_EQ(0.0, calculateEnergyCharge(0.0));
}

TEST(CalculateEnergyCharge, InsideFirstSlab)
{
    EXPECT_NEAR(175.0, calculateEnergyCharge(50.0), 1e-9); /* 50 x 3.50 */
}

TEST(CalculateEnergyCharge, ExactlyAtFirstSlabLimit)
{
    EXPECT_NEAR(350.0, calculateEnergyCharge(100.0), 1e-9);
}

TEST(CalculateEnergyCharge, OneUnitAboveSlabLimitUsesNextRate)
{
    EXPECT_NEAR(355.0, calculateEnergyCharge(101.0), 1e-9); /* 350 + 1 x 5.00 */
}

TEST(CalculateEnergyCharge, UsesAllFourSlabs)
{
    /* 100x3.5 + 100x5 + 200x7 + 100x8.5 = 350 + 500 + 1400 + 850 */
    EXPECT_NEAR(3100.0, calculateEnergyCharge(500.0), 1e-9);
}

TEST(CalculateTotalBill, ZeroUnitsStillPayFixedCharge)
{
    EXPECT_DOUBLE_EQ(FIXED_CHARGE, calculateTotalBill(0.0));
}

TEST(CalculateTotalBill, AddsFixedChargeAndDuty)
{
    /* energy 3100 + fixed 50 + duty 5% of 3100 (155) = 3305 */
    EXPECT_NEAR(3305.0, calculateTotalBill(500.0), 1e-9);
}

TEST(CalculateTotalBill, NegativeUnitsAreTreatedAsZero)
{
    EXPECT_DOUBLE_EQ(FIXED_CHARGE, calculateTotalBill(-10.0));
}

TEST(UsageLevel, ClassifiesAroundTheLimits)
{
    EXPECT_EQ("Low", std::string(usageLevel(0.0)));
    EXPECT_EQ("Low", std::string(usageLevel(LOW_LIMIT)));
    EXPECT_EQ("Moderate", std::string(usageLevel(LOW_LIMIT + 0.01)));
    EXPECT_EQ("Moderate", std::string(usageLevel(MODERATE_LIMIT)));
    EXPECT_EQ("High", std::string(usageLevel(HIGH_LIMIT)));
    EXPECT_EQ("Very high", std::string(usageLevel(HIGH_LIMIT + 0.01)));
}