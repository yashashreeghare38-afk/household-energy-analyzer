
#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <string>

extern "C" {
#include "report.h"
#include "config.h"
}

// Test fixture for report functions
class ReportTest : public ::testing::Test {
protected:
    ApplianceList list;

    void SetUp() override {
        initList(&list);

        addAppliance(&list, "Fan", 75, 8, 1);
        addAppliance(&list, "TV", 100, 5, 1);
        addAppliance(&list, "AC", 1500, 4, 1);
    }
};

TEST_F(ReportTest, CalculatesPercentageCorrectly) {
    EXPECT_DOUBLE_EQ(percentOf(25, 100), 25.0);
}

TEST_F(ReportTest, ZeroTotalReturnsZero) {
    EXPECT_DOUBLE_EQ(percentOf(25, 0), 0.0);
}

TEST_F(ReportTest, FindsHighestConsumer) {
    EXPECT_EQ(findTopConsumer(&list), 2);
}

TEST_F(ReportTest, EmptyListReturnsMinusOne) {
    ApplianceList emptyList;
    initList(&emptyList);

    EXPECT_EQ(findTopConsumer(&emptyList), -1);
}

TEST_F(ReportTest, NullListReturnsMinusOne) {
    EXPECT_EQ(findTopConsumer(nullptr), -1);
}

TEST_F(ReportTest, PrintsTableSuccessfully) {
    FILE *file = tmpfile();

    ASSERT_NE(file, nullptr);

    EXPECT_EQ(printTable(&list, file), RESULT_OK);

    fclose(file);
}

TEST_F(ReportTest, PrintTableRejectsNullArguments) {
    FILE *file = tmpfile();

    ASSERT_NE(file, nullptr);

    EXPECT_EQ(printTable(nullptr, file), RESULT_INVALID);
    EXPECT_EQ(printTable(&list, nullptr), RESULT_INVALID);

    fclose(file);
}

TEST_F(ReportTest, PrintsBillSuccessfully) {
    FILE *file = tmpfile();

    ASSERT_NE(file, nullptr);

    EXPECT_EQ(printBill(&list, file), RESULT_OK);

    fclose(file);
}

TEST_F(ReportTest, PrintBillRejectsNullArguments) {
    FILE *file = tmpfile();

    ASSERT_NE(file, nullptr);

    EXPECT_EQ(printBill(nullptr, file), RESULT_INVALID);
    EXPECT_EQ(printBill(&list, nullptr), RESULT_INVALID);

    fclose(file);
}

TEST_F(ReportTest, SavesReportSuccessfully) {
    const char *filename = "test_report_output.txt";

    EXPECT_EQ(saveReport(&list, filename), RESULT_OK);

    std::ifstream file(filename);
    EXPECT_TRUE(file.good());

    file.close();
    std::remove(filename);
}

TEST_F(ReportTest, EmptyListCannotBeSaved) {
    ApplianceList emptyList;
    initList(&emptyList);

    EXPECT_EQ(
        saveReport(&emptyList, "empty_report.txt"),
        RESULT_EMPTY
    );
}

TEST_F(ReportTest, SaveReportRejectsNullArguments) {
    EXPECT_EQ(saveReport(nullptr, "test_report_output.txt"),
              RESULT_INVALID);

    EXPECT_EQ(saveReport(&list, nullptr),
              RESULT_INVALID);
}
