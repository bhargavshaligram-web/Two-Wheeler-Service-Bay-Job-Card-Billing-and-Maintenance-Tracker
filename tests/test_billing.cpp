#include <gtest/gtest.h>
#include "billing.h"

TEST(BillingTest, CalculateBillWithGstAndZeroBoundary) {
    JobCard c = {1, "MH12AB1234", "Rohan", 10000, 7500, 600.0, 400.0, JOB_COMPLETED, 1};
    double total = 0.0;
    ASSERT_EQ(calculateBill(&c, &total), OK);
    EXPECT_NEAR(total, 1180.0, 1e-6);

    JobCard zero = {2, "MH12AB1234", "Rohan", 0, 0, 0.0, 0.0, JOB_OPEN, 0};
    ASSERT_EQ(calculateBill(&zero, &total), OK);
    EXPECT_NEAR(total, 0.0, 1e-6);
}

TEST(BillingTest, CalculateBillRejectsInvalidAndNull) {
    JobCard bad = {1, "MH12AB1234", "Rohan", 10000, 7500, -10.0, 0.0, JOB_OPEN, 0};
    double total = 0.0;
    EXPECT_EQ(calculateBill(nullptr, &total), ERR_NULL);
    EXPECT_EQ(calculateBill(&bad, &total), ERR_INVALID);
}

TEST(BillingTest, MaintenanceStatusThresholds) {
    int kmLeft = 0;
    MaintStatus ms = MAINT_OK;

    JobCard ok = {1, "MH12AB1234", "A", 10000, 9000, 0.0, 0.0, JOB_OPEN, 0};
    ASSERT_EQ(getMaintStatus(&ok, &kmLeft, &ms), OK);
    EXPECT_EQ(kmLeft, 2000);
    EXPECT_EQ(ms, MAINT_OK);

    JobCard soon = {2, "MH12AB1234", "B", 11500, 9000, 0.0, 0.0, JOB_OPEN, 0};
    ASSERT_EQ(getMaintStatus(&soon, &kmLeft, &ms), OK);
    EXPECT_EQ(kmLeft, DUE_SOON_KM);
    EXPECT_EQ(ms, MAINT_DUE_SOON);

    JobCard over = {3, "MH12AB1234", "C", 12000, 9000, 0.0, 0.0, JOB_OPEN, 0};
    ASSERT_EQ(getMaintStatus(&over, &kmLeft, &ms), OK);
    EXPECT_EQ(kmLeft, 0);
    EXPECT_EQ(ms, MAINT_OVERDUE);
}

TEST(BillingTest, RevenuePaidAndUnpaidTotals) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    JobCard paid = {1, "MH12AB1234", "A", 5000, 2000, 100.0, 0.0, JOB_DELIVERED, 1};
    JobCard unpaid = {2, "MH12CD5678", "B", 5000, 2000, 200.0, 0.0, JOB_OPEN, 0};
    ASSERT_EQ(addCard(&s, &paid), OK);
    ASSERT_EQ(addCard(&s, &unpaid), OK);

    double paidSum = 0.0;
    double unpaidSum = 0.0;
    ASSERT_EQ(calculateRevenue(&s, &paidSum, &unpaidSum), OK);
    EXPECT_NEAR(paidSum, 118.0, 1e-6);
    EXPECT_NEAR(unpaidSum, 236.0, 1e-6);
}

TEST(BillingTest, FilterOverdueReturnsMatchingIndices) {
    JobStore s;
    ASSERT_EQ(initStore(&s), OK);
    JobCard ok = {1, "MH12AB1234", "A", 5000, 4000, 0.0, 0.0, JOB_OPEN, 0};
    JobCard over1 = {2, "MH12CD5678", "B", 8000, 5000, 0.0, 0.0, JOB_OPEN, 0};
    JobCard over2 = {3, "MH12EF9012", "C", 9500, 6000, 0.0, 0.0, JOB_OPEN, 0};
    ASSERT_EQ(addCard(&s, &ok), OK);
    ASSERT_EQ(addCard(&s, &over1), OK);
    ASSERT_EQ(addCard(&s, &over2), OK);

    int out[MAX_RECORDS];
    EXPECT_EQ(filterOverdue(&s, out, MAX_RECORDS), 2);
    EXPECT_EQ(out[0], 1);
    EXPECT_EQ(out[1], 2);
    EXPECT_EQ(filterOverdue(nullptr, out, MAX_RECORDS), 0);
}
