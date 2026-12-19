#include <gtest/gtest.h>
#include "file_handler.h"
#include <cstdio>

TEST(FileHandlerTest, SaveAndLoadRoundTrip) {
    const char *path = "tests/tmp_roundtrip.txt";
    JobStore orig;
    JobStore loaded;
    ASSERT_EQ(initStore(&orig), OK);
    ASSERT_EQ(initStore(&loaded), OK);

    JobCard c = {701, "MH12FT1234", "Test User", 15000, 12000, 450.0, 350.0, JOB_COMPLETED, 1};
    ASSERT_EQ(addCard(&orig, &c), OK);
    ASSERT_EQ(saveToFile(&orig, path), OK);
    ASSERT_EQ(loadFromFile(&loaded, path), OK);
    std::remove(path);

    ASSERT_EQ(loaded.count, 1);
    EXPECT_EQ(loaded.list[0].id, 701);
    EXPECT_STREQ(loaded.list[0].customer, "Test User");
}

TEST(FileHandlerTest, EmptyStoreBoundary) {
    const char *path = "tests/tmp_empty.txt";
    JobStore orig;
    JobStore loaded;
    ASSERT_EQ(initStore(&orig), OK);
    ASSERT_EQ(initStore(&loaded), OK);
    ASSERT_EQ(saveToFile(&orig, path), OK);
    ASSERT_EQ(loadFromFile(&loaded, path), OK);
    std::remove(path);
    EXPECT_EQ(loaded.count, 0);
}

TEST(FileHandlerTest, MissingMalformedAndNullErrors) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    EXPECT_EQ(loadFromFile(&s, "tests/tmp_missing.txt"), ERR_FILE);
    EXPECT_EQ(saveToFile(nullptr, "tests/tmp.txt"), ERR_NULL);

    const char *bad = "tests/tmp_bad.txt";
    FILE *fp = std::fopen(bad, "w");
    ASSERT_NE(fp, nullptr);
    std::fputs("BAD|LINE|ONLY\n", fp);
    std::fclose(fp);
    EXPECT_EQ(loadFromFile(&s, bad), ERR_INVALID);
    std::remove(bad);
}
