#include <gtest/gtest.h>
#include "job_card.h"

TEST(JobCardTest, RegValidationBoundaries) {
    EXPECT_EQ(isValidReg("MH12AB1234"), 1);
    EXPECT_EQ(isValidReg("AB1234"), 1);
    EXPECT_EQ(isValidReg("MH12AB123456"), 1);
    EXPECT_EQ(isValidReg("AB123"), 0);
    EXPECT_EQ(isValidReg("MH12AB1234567"), 0);
    EXPECT_EQ(isValidReg("MH-12-AB"), 0);
    EXPECT_EQ(isValidReg(nullptr), 0);
}

TEST(JobCardTest, AddFindAndUppercaseReg) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    JobCard c = {101, "mh12ab1234", "Rohan", 10000, 7500, 500.0, 300.0, JOB_OPEN, 0};
    ASSERT_EQ(addCard(&s, &c), OK);
    EXPECT_EQ(findById(&s, 101), 0);
    EXPECT_STREQ(s.list[0].reg, "MH12AB1234");
}

TEST(JobCardTest, RejectDuplicateAndInvalidOdo) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    JobCard ok = {101, "MH12AB1234", "Rohan", 10000, 7500, 500.0, 300.0, JOB_OPEN, 0};
    JobCard badOdo = {102, "MH12AB1234", "Rohan", 5000, 6000, 0.0, 0.0, JOB_OPEN, 0};
    ASSERT_EQ(addCard(&s, &ok), OK);
    EXPECT_EQ(addCard(&s, &ok), ERR_DUP);
    EXPECT_EQ(addCard(&s, &badOdo), ERR_INVALID);
}

TEST(JobCardTest, FullStoreBoundary) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    for (int i = 1; i <= MAX_RECORDS; i++) {
        JobCard c = {i, "MH12AB", "Test User", 5000, 2000, 500.0, 300.0, JOB_OPEN, 0};
        ASSERT_EQ(addCard(&s, &c), OK);
    }
    JobCard extra = {MAX_RECORDS + 1, "MH12AB", "Extra", 5000, 2000, 0.0, 0.0, JOB_OPEN, 0};
    EXPECT_EQ(addCard(&s, &extra), ERR_FULL);
}

TEST(JobCardTest, UpdateDeleteAndNullChecks) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    JobCard c1 = {10, "MH12AA1111", "A", 4000, 1000, 100.0, 100.0, JOB_OPEN, 0};
    JobCard c2 = {20, "MH12BB2222", "B", 6000, 3000, 100.0, 100.0, JOB_OPEN, 0};
    ASSERT_EQ(addCard(&s, &c1), OK);
    ASSERT_EQ(addCard(&s, &c2), OK);

    EXPECT_EQ(updateStatus(&s, 10, JOB_COMPLETED), OK);
    EXPECT_EQ(s.list[0].status, JOB_COMPLETED);
    EXPECT_EQ(updateStatus(&s, 999, JOB_COMPLETED), ERR_NOT_FOUND);
    EXPECT_EQ(deleteCard(&s, 10), OK);
    EXPECT_EQ(s.count, 1);
    EXPECT_EQ(s.list[0].id, 20);
    EXPECT_EQ(initStore(nullptr), ERR_NULL);
}

TEST(JobCardTest, UpdatePaymentValidationAndToggle) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    JobCard c = {10, "MH12AA1111", "A", 4000, 1000, 100.0, 100.0, JOB_OPEN, 0};
    ASSERT_EQ(addCard(&s, &c), OK);

    EXPECT_EQ(updatePayment(&s, 10, 1), OK);
    EXPECT_EQ(s.list[0].isPaid, 1);
    EXPECT_EQ(updatePayment(&s, 10, 2), ERR_INVALID);
    EXPECT_EQ(updatePayment(&s, 999, 0), ERR_NOT_FOUND);
    EXPECT_EQ(updatePayment(nullptr, 10, 1), ERR_NULL);
}
