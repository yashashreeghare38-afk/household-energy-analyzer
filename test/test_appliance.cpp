#include <gtest/gtest.h>

#include <cstdio>

extern "C" {
#include "appliance.h"
}

/* Puts "Device0", "Device1" ... into the list (each uses 100 W for 1 hour). */
static void fillList(ApplianceList *list, int howMany)
{
    char name[NAME_SIZE];

    for (int i = 0; i < howMany; i++) {
        std::snprintf(name, sizeof(name), "Device%d", i);
        ASSERT_EQ(RESULT_OK, addAppliance(list, name, 100.0, 1.0, 1));
    }
}

TEST(AddAppliance, StoresAValidAppliance)
{
    ApplianceList list;
    initList(&list);

    ASSERT_EQ(RESULT_OK, addAppliance(&list, "Fan", 75.0, 10.0, 4));
    ASSERT_EQ(1, list.count);
    EXPECT_STREQ("Fan", list.items[0].name);
    EXPECT_DOUBLE_EQ(75.0, list.items[0].watts);
    EXPECT_DOUBLE_EQ(10.0, list.items[0].hoursPerDay);
    EXPECT_EQ(4, list.items[0].quantity);
}

TEST(AddAppliance, RejectsInvalidValuesAndKeepsListEmpty)
{
    ApplianceList list;
    initList(&list);

    EXPECT_EQ(RESULT_INVALID, addAppliance(&list, "", 75.0, 10.0, 1));
    EXPECT_EQ(RESULT_INVALID, addAppliance(&list, "Fan", -1.0, 10.0, 1));
    EXPECT_EQ(RESULT_INVALID, addAppliance(&list, "Fan", 75.0, 25.0, 1));
    EXPECT_EQ(RESULT_INVALID, addAppliance(&list, "Fan", 75.0, 10.0, 0));
    EXPECT_EQ(RESULT_INVALID, addAppliance(nullptr, "Fan", 75.0, 10.0, 1));
    EXPECT_EQ(0, list.count);
}

TEST(AddAppliance, RejectsDuplicateNameEvenWithDifferentCapitals)
{
    ApplianceList list;
    initList(&list);

    ASSERT_EQ(RESULT_OK, addAppliance(&list, "Heater", 2000.0, 1.0, 1));
    EXPECT_EQ(RESULT_DUPLICATE, addAppliance(&list, "hEaTeR", 1000.0, 2.0, 1));
    EXPECT_EQ(1, list.count);
}

TEST(AddAppliance, RejectsNewItemWhenListIsFull)
{
    ApplianceList list;
    initList(&list);

    fillList(&list, MAX_APPLIANCES);
    ASSERT_EQ(MAX_APPLIANCES, list.count);
    EXPECT_EQ(RESULT_FULL, addAppliance(&list, "OneTooMany", 100.0, 1.0, 1));
    EXPECT_EQ(MAX_APPLIANCES, list.count);
}

TEST(FindAppliance, ReturnsPositionOrMinusOne)
{
    ApplianceList list;
    initList(&list);
    fillList(&list, 3);

    EXPECT_EQ(2, findAppliance(&list, "device2"));
    EXPECT_EQ(-1, findAppliance(&list, "Toaster"));
    EXPECT_EQ(-1, findAppliance(nullptr, "Toaster"));
}

TEST(RemoveAppliance, RemovesMiddleItemAndKeepsOrder)
{
    ApplianceList list;
    initList(&list);
    fillList(&list, 3);

    ASSERT_EQ(RESULT_OK, removeAppliance(&list, "Device1"));
    ASSERT_EQ(2, list.count);
    EXPECT_STREQ("Device0", list.items[0].name);
    EXPECT_STREQ("Device2", list.items[1].name);
}

TEST(RemoveAppliance, MissingNameAndEmptyList)
{
    ApplianceList list;
    initList(&list);

    EXPECT_EQ(RESULT_NOT_FOUND, removeAppliance(&list, "Fan"));
    EXPECT_EQ(RESULT_INVALID, removeAppliance(nullptr, "Fan"));
    EXPECT_EQ(RESULT_INVALID, removeAppliance(&list, nullptr));
}

TEST(MonthlyKwh, UsesWattsQuantityHoursAndDays)
{
    Appliance fan = {"Fan", 75.0, 10.0, 4};

    /* 75 W x 4 pieces x 10 hours x 30 days / 1000 = 90 kWh */
    EXPECT_NEAR(90.0, monthlyKwh(&fan), 1e-9);
}

TEST(MonthlyKwh, NullGivesZero)
{
    EXPECT_DOUBLE_EQ(0.0, monthlyKwh(nullptr));
}

TEST(TotalKwh, AddsAllAppliances)
{
    ApplianceList list;
    initList(&list);

    EXPECT_DOUBLE_EQ(0.0, totalKwh(&list));
    EXPECT_DOUBLE_EQ(0.0, totalKwh(nullptr));

    ASSERT_EQ(RESULT_OK, addAppliance(&list, "A", 1000.0, 1.0, 1)); /* 30 kWh */
    ASSERT_EQ(RESULT_OK, addAppliance(&list, "B", 500.0, 2.0, 2));  /* 60 kWh */
    EXPECT_NEAR(90.0, totalKwh(&list), 1e-9);
}

TEST(SortByKwh, PutsBiggestUserFirst)
{
    ApplianceList list;
    initList(&list);

    ASSERT_EQ(RESULT_OK, addAppliance(&list, "Small", 10.0, 1.0, 1));
    ASSERT_EQ(RESULT_OK, addAppliance(&list, "Large", 2000.0, 5.0, 1));
    ASSERT_EQ(RESULT_OK, addAppliance(&list, "Medium", 500.0, 2.0, 1));

    sortByKwh(&list);
    EXPECT_STREQ("Large", list.items[0].name);
    EXPECT_STREQ("Medium", list.items[1].name);
    EXPECT_STREQ("Small", list.items[2].name);
}

TEST(SortByKwh, EmptyListAndNullAreSafe)
{
    ApplianceList list;
    initList(&list);

    sortByKwh(&list);
    sortByKwh(nullptr);
    EXPECT_EQ(0, list.count);
}