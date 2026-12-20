#include <gtest/gtest.h>

#include <limits>
#include <string>

extern "C" {
#include "config.h"
#include "validation.h"
}

TEST(IsValidName, AcceptsNormalName)
{
    EXPECT_EQ(1, isValidName("Air Conditioner"));
}

TEST(IsValidName, RejectsNullEmptyBlankAndComma)
{
    EXPECT_EQ(0, isValidName(nullptr));
    EXPECT_EQ(0, isValidName(""));
    EXPECT_EQ(0, isValidName("     "));
    EXPECT_EQ(0, isValidName("TV,Large"));
}

TEST(IsValidName, LengthLimit)
{
    std::string longestAllowed(NAME_SIZE - 1, 'a');
    std::string tooLong(NAME_SIZE, 'a');

    EXPECT_EQ(1, isValidName(longestAllowed.c_str()));
    EXPECT_EQ(0, isValidName(tooLong.c_str()));
}

TEST(IsValidPower, AcceptsValuesInsideRange)
{
    EXPECT_EQ(1, isValidPower(0.1));
    EXPECT_EQ(1, isValidPower(MAX_POWER));
}

TEST(IsValidPower, RejectsZeroNegativeTooBigAndNaN)
{
    EXPECT_EQ(0, isValidPower(0.0));
    EXPECT_EQ(0, isValidPower(-50.0));
    EXPECT_EQ(0, isValidPower(MAX_POWER + 0.01));
    EXPECT_EQ(0, isValidPower(std::numeric_limits<double>::quiet_NaN()));
}

TEST(IsValidHours, FullDayAllowedMoreThanADayRejected)
{
    EXPECT_EQ(1, isValidHours(24.0));
    EXPECT_EQ(0, isValidHours(24.01));
    EXPECT_EQ(0, isValidHours(0.0));
    EXPECT_EQ(0, isValidHours(-1.0));
}

TEST(IsValidQuantity, LimitsAreChecked)
{
    EXPECT_EQ(1, isValidQuantity(MIN_QUANTITY));
    EXPECT_EQ(1, isValidQuantity(MAX_QUANTITY));
    EXPECT_EQ(0, isValidQuantity(MIN_QUANTITY - 1));
    EXPECT_EQ(0, isValidQuantity(MAX_QUANTITY + 1));
}

TEST(ToDouble, ConvertsCleanNumber)
{
    double value = 0.0;

    EXPECT_EQ(1, toDouble("12.5", &value));
    EXPECT_DOUBLE_EQ(12.5, value);
    EXPECT_EQ(1, toDouble("  7 \n", &value));
    EXPECT_DOUBLE_EQ(7.0, value);
}

TEST(ToDouble, RejectsTextAndLeavesValueUnchanged)
{
    double value = 99.0;

    EXPECT_EQ(0, toDouble("abc", &value));
    EXPECT_EQ(0, toDouble("", &value));
    EXPECT_EQ(0, toDouble("   ", &value));
    EXPECT_EQ(0, toDouble("12abc", &value));
    EXPECT_DOUBLE_EQ(99.0, value);
}

TEST(ToDouble, RejectsNullPointers)
{
    double value = 0.0;

    EXPECT_EQ(0, toDouble(nullptr, &value));
    EXPECT_EQ(0, toDouble("1", nullptr));
}

TEST(ToInt, ConvertsWholeNumbers)
{
    int value = 0;

    EXPECT_EQ(1, toInt("42", &value));
    EXPECT_EQ(42, value);
    EXPECT_EQ(1, toInt(" -3 ", &value));
    EXPECT_EQ(-3, value);
}

TEST(ToInt, RejectsDecimalsTextAndHugeNumbers)
{
    int value = 5;

    EXPECT_EQ(0, toInt("4.5", &value));
    EXPECT_EQ(0, toInt("abc", &value));
    EXPECT_EQ(0, toInt("", &value));
    EXPECT_EQ(0, toInt("99999999999999999999", &value));
    EXPECT_EQ(5, value);
}