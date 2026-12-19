#ifndef BILLING_H
#define BILLING_H

#include "job_card.h"

#define GST_RATE 0.18
#define SERVICE_INTERVAL_KM 3000
#define DUE_SOON_KM 500

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MAINT_OK = 0,
    MAINT_DUE_SOON = 1,
    MAINT_OVERDUE = 2
} MaintStatus;

// Computes (parts + labor) * (1 + GST_RATE) into *outTotal.
StatusCode calculateBill(const JobCard *card, double *outTotal);

// Classifies periodic maintenance status and writes remaining km to *outKmLeft.
StatusCode getMaintStatus(const JobCard *card, int *outKmLeft, MaintStatus *outStatus);

// Collects indices of overdue job cards into outIdx; returns count found.
int filterOverdue(const JobStore *store, int *outIdx, int maxResults);

// Sums paid and unpaid grand totals across all stored job cards.
StatusCode calculateRevenue(const JobStore *store, double *outPaid, double *outUnpaid);

// Returns readable label for MaintStatus.
const char *maintName(MaintStatus status);

#ifdef __cplusplus
}
#endif

#endif // BILLING_H 
