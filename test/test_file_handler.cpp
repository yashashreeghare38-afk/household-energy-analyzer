#include <gtest/gtest.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

extern "C" {
#include "file_handler.h"
}

/* A temporary file that is deleted when the test ends. */
class TempFile {
public:
    explicit TempFile(const std::string &name)
        : path_((std::filesystem::temp_directory_path() / name).string())
    {
        std::remove(path_.c_str());
    }

    ~TempFile() { std::remove(path_.c_str()); }

    const char *path() const { return path_.c_str(); }

    void write(const std::string &content) const
    {
        std::ofstream out(path_);
        out << content;
    }

private:
    std::string path_;
};

TEST(FileHandler, SaveThenLoadGivesSameData)
{
    TempFile file("energy_test_roundtrip.txt");
    ApplianceList original;
    ApplianceList loaded;
    initList(&original);
    initList(&loaded);
    ASSERT_EQ(RESULT_OK, addAppliance(&original, "Air Conditioner", 1500.0, 6.0, 1));
    ASSERT_EQ(RESULT_OK, addAppliance(&original, "Fan", 75.0, 10.5, 4));

    ASSERT_EQ(RESULT_OK, saveToFile(&original, file.path()));
    ASSERT_EQ(RESULT_OK, loadFromFile(&loaded, file.path()));

    ASSERT_EQ(2, loaded.count);
    EXPECT_STREQ("Air Conditioner", loaded.items[0].name);
    EXPECT_DOUBLE_EQ(1500.0, loaded.items[0].watts);
    EXPECT_DOUBLE_EQ(10.5, loaded.items[1].hoursPerDay);
    EXPECT_EQ(4, loaded.items[1].quantity);
}

TEST(FileHandler, MissingFileGivesFileError)
{
    ApplianceList list;
    initList(&list);

    EXPECT_EQ(RESULT_FILE, loadFromFile(&list, "this_file_does_not_exist.txt"));
}

TEST(FileHandler, SavingToANonExistingFolderGivesFileError)
{
    ApplianceList list;
    initList(&list);

    EXPECT_EQ(RESULT_FILE, saveToFile(&list, "no_such_folder/out.txt"));
}

TEST(FileHandler, CommentsAndEmptyLinesAreSkipped)
{
    TempFile file("energy_test_comments.txt");
    ApplianceList list;
    initList(&list);
    file.write("# header\n\nFan,75,10,4\n   \n# another\nLamp,9,5,2\n");

    ASSERT_EQ(RESULT_OK, loadFromFile(&list, file.path()));
    EXPECT_EQ(2, list.count);
}

TEST(FileHandler, LastLineWithoutNewlineIsAccepted)
{
    TempFile file("energy_test_nonewline.txt");
    ApplianceList list;
    initList(&list);
    file.write("Fan,75,10,4");

    ASSERT_EQ(RESULT_OK, loadFromFile(&list, file.path()));
    EXPECT_EQ(1, list.count);
}

TEST(FileHandler, OneBadLineRejectsFileAndKeepsOldList)
{
    TempFile file("energy_test_invalid.txt");
    ApplianceList list;
    initList(&list);
    ASSERT_EQ(RESULT_OK, addAppliance(&list, "Existing", 100.0, 1.0, 1));
    file.write("Fan,75,10,4\nBroken,abc,5,1\n");

    EXPECT_EQ(RESULT_INVALID, loadFromFile(&list, file.path()));
    ASSERT_EQ(1, list.count);
    EXPECT_STREQ("Existing", list.items[0].name);
}

TEST(FileHandler, WrongNumberOfFieldsOrOutOfRangeValuesAreInvalid)
{
    TempFile file("energy_test_fields.txt");
    ApplianceList list;
    initList(&list);

    file.write("Fan,75,10\n"); /* too few fields */
    EXPECT_EQ(RESULT_INVALID, loadFromFile(&list, file.path()));

    file.write("Fan,75,10,4,extra\n"); /* too many fields */
    EXPECT_EQ(RESULT_INVALID, loadFromFile(&list, file.path()));

    file.write("Fan,75,30,4\n"); /* 30 hours in a day */
    EXPECT_EQ(RESULT_INVALID, loadFromFile(&list, file.path()));
}

TEST(FileHandler, SameNameTwiceIsInvalid)
{
    TempFile file("energy_test_duplicates.txt");
    ApplianceList list;
    initList(&list);
    file.write("Fan,75,10,4\nfan,60,8,1\n");

    EXPECT_EQ(RESULT_INVALID, loadFromFile(&list, file.path()));
}

TEST(FileHandler, NullArgumentsAreRejected)
{
    ApplianceList list;
    initList(&list);

    EXPECT_EQ(RESULT_INVALID, saveToFile(nullptr, "x.txt"));
    EXPECT_EQ(RESULT_INVALID, loadFromFile(&list, nullptr));
}