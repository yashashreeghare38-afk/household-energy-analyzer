#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>

extern "C" {
#include "file_handler.h"
}

TEST(FileHandler, SaveAndLoad)
{
    ApplianceList list, loaded;
    initList(&list);
    initList(&loaded);

    addAppliance(&list, "Fan", 75, 10, 2);

    EXPECT_EQ(RESULT_OK, saveToFile(&list, "test.txt"));
    EXPECT_EQ(RESULT_OK, loadFromFile(&loaded, "test.txt"));

    EXPECT_EQ(1, loaded.count);
    EXPECT_STREQ("Fan", loaded.items[0].name);

    std::remove("test.txt");
}

TEST(FileHandler, MissingFile)
{
    ApplianceList list;
    initList(&list);

    EXPECT_EQ(RESULT_FILE,
              loadFromFile(&list, "missing.txt"));
}

TEST(FileHandler, InvalidData)
{
    ApplianceList list;
    initList(&list);

    std::ofstream file("test.txt");
    file << "Fan,abc,10,2\n";
    file.close();

    EXPECT_EQ(RESULT_INVALID,
              loadFromFile(&list, "test.txt"));

    std::remove("test.txt");
}

TEST(FileHandler, DuplicateNames)
{
    ApplianceList list;
    initList(&list);

    std::ofstream file("test.txt");
    file << "Fan,75,10,2\nfan,60,8,1\n";
    file.close();

    EXPECT_EQ(RESULT_INVALID,
              loadFromFile(&list, "test.txt"));

    std::remove("test.txt");
}

TEST(FileHandler, NullArguments)
{
    ApplianceList list;
    initList(&list);

    EXPECT_EQ(RESULT_INVALID,
              saveToFile(nullptr, "test.txt"));

    EXPECT_EQ(RESULT_INVALID,
              loadFromFile(&list, nullptr));
}
