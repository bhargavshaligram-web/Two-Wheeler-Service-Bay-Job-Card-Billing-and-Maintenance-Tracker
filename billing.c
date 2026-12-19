#include "billing.h"

#include <stddef.h>

StatusCode calculateBill(const JobCard *card, double *outTotal) {
    if (card == NULL || outTotal == NULL) {
        return ERR_NULL;
    }
    StatusCode st = isValidCard(card);
    if (st != OK) {
        return st;
    }
    // Apply GST on combined parts and labor cost.
    *outTotal = (card->partsCost + card->laborCost) * (1.0 + GST_RATE);
    return OK;
}

StatusCode getMaintStatus(const JobCard *card, int *outKmLeft, MaintStatus *outStatus) {
    if (card == NULL || outKmLeft == NULL || outStatus == NULL) {
        return ERR_NULL;
    }
    StatusCode st = isValidCard(card);
    if (st != OK) {
        return st;
    }

    int kmLeft = (card->lastOdoKm + SERVICE_INTERVAL_KM) - card->odoKm;
    *outKmLeft = kmLeft;
    if (kmLeft <= 0) {
        *outStatus = MAINT_OVERDUE;
    } else if (kmLeft <= DUE_SOON_KM) {
        *outStatus = MAINT_DUE_SOON;
    } else {
        *outStatus = MAINT_OK;
    }
    return OK;
}

int filterOverdue(const JobStore *store, int *outIdx, int maxResults) {
    if (store == NULL || outIdx == NULL || maxResults <= 0) {
        return 0;
    }
    int found = 0;
    for (int i = 0; i < store->count && found < maxResults; i++) {
        int kmLeft = 0;
        MaintStatus ms = MAINT_OK;
        if (getMaintStatus(&store->list[i], &kmLeft, &ms) == OK && ms == MAINT_OVERDUE) {
            outIdx[found++] = i;
        }
    }
    return found;
}

StatusCode calculateRevenue(const JobStore *store, double *outPaid, double *outUnpaid) {
    if (store == NULL || outPaid == NULL || outUnpaid == NULL) {
        return ERR_NULL;
    }
    double paid = 0.0;
    double unpaid = 0.0;

    for (int i = 0; i < store->count; i++) {
        double total = 0.0;
        StatusCode st = calculateBill(&store->list[i], &total);
        if (st != OK) {
            return st;
        }
        if (store->list[i].isPaid) {
            paid += total;
        } else {
            unpaid += total;
        }
    }
    *outPaid = paid;
    *outUnpaid = unpaid;
    return OK;
}

const char *maintName(MaintStatus status) {
    static const char *const names[] = {"OK", "DUE SOON", "OVERDUE"};
    return ((int)status >= MAINT_OK && (int)status <= MAINT_OVERDUE) ? names[status] : "UNKNOWN";
}
