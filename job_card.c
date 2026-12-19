#include "job_card.h"

#include <ctype.h>
#include <math.h>
#include <string.h>

// Rejects empty strings, oversized text, and pipe/newline delimiters.
static int isValidText(const char *s, size_t maxLen) {
    size_t len = (s != NULL) ? strlen(s) : 0;
    if (len == 0 || len >= maxLen) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (s[i] == '|' || s[i] == '\r' || s[i] == '\n') {
            return 0;
        }
    }
    return 1;
}

StatusCode initStore(JobStore *store) {
    if (store == NULL) {
        return ERR_NULL;
    }
    memset(store, 0, sizeof(*store));
    store->nextId = 1;
    return OK;
}

int isValidReg(const char *reg) {
    size_t len = (reg != NULL) ? strlen(reg) : 0;
    if (len < MIN_REG_LEN || len > MAX_REG_LEN) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)reg[i])) {
            return 0;
        }
    }
    return 1;
}

StatusCode isValidCard(const JobCard *c) {
    if (c == NULL) {
        return ERR_NULL;
    }
    if (c->id <= 0 || !isValidReg(c->reg) || !isValidText(c->customer, MAX_NAME)
        || c->odoKm < 0 || c->odoKm > MAX_ODO
        || c->lastOdoKm < 0 || c->lastOdoKm > c->odoKm
        || !isfinite(c->partsCost) || c->partsCost < 0.0 || c->partsCost > MAX_PARTS_COST
        || !isfinite(c->laborCost) || c->laborCost < 0.0 || c->laborCost > MAX_LABOR_COST
        || (int)c->status < JOB_OPEN || (int)c->status > JOB_DELIVERED
        || (c->isPaid != 0 && c->isPaid != 1)) {
        return ERR_INVALID;
    }
    return OK;
}

StatusCode addCard(JobStore *store, const JobCard *card) {
    if (store == NULL || card == NULL) {
        return ERR_NULL;
    }
    if (store->count < 0 || store->count >= MAX_RECORDS) {
        return ERR_FULL;
    }
    StatusCode st = isValidCard(card);
    if (st != OK) {
        return st;
    }
    if (findById(store, card->id) != -1) {
        return ERR_DUP;
    }

    JobCard copy = *card;
    for (size_t i = 0; copy.reg[i] != '\0'; i++) {
        copy.reg[i] = (char)toupper((unsigned char)copy.reg[i]);
    }
    store->list[store->count++] = copy;
    if (copy.id >= store->nextId) {
        store->nextId = copy.id + 1;
    }
    return OK;
}

int findById(const JobStore *store, int id) {
    if (store == NULL || id <= 0) {
        return -1;
    }
    for (int i = 0; i < store->count; i++) {
        if (store->list[i].id == id) {
            return i;
        }
    }
    return -1;
}

StatusCode updateStatus(JobStore *store, int id, JobStatus newStatus) {
    if (store == NULL) {
        return ERR_NULL;
    }
    if ((int)newStatus < JOB_OPEN || (int)newStatus > JOB_DELIVERED) {
        return ERR_INVALID;
    }
    if (store->count == 0) {
        return ERR_EMPTY;
    }
    int idx = findById(store, id);
    if (idx == -1) {
        return ERR_NOT_FOUND;
    }
    store->list[idx].status = newStatus;
    return OK;
}

StatusCode updatePayment(JobStore *store, int id, int isPaid) {
    if (store == NULL) {
        return ERR_NULL;
    }
    if (isPaid != 0 && isPaid != 1) {
        return ERR_INVALID;
    }
    if (store->count == 0) {
        return ERR_EMPTY;
    }
    int idx = findById(store, id);
    if (idx == -1) {
        return ERR_NOT_FOUND;
    }
    store->list[idx].isPaid = isPaid;
    return OK;
}

StatusCode deleteCard(JobStore *store, int id) {
    if (store == NULL) {
        return ERR_NULL;
    }
    if (store->count == 0) {
        return ERR_EMPTY;
    }
    int idx = findById(store, id);
    if (idx == -1) {
        return ERR_NOT_FOUND;
    }
    for (int i = idx; i < store->count - 1; i++) {
        store->list[i] = store->list[i + 1];
    }
    memset(&store->list[--store->count], 0, sizeof(JobCard));
    return OK;
}

const char *statusName(JobStatus status) {
    static const char *const names[] = {"Open", "In Progress", "Completed", "Delivered"};
    return ((int)status >= JOB_OPEN && (int)status <= JOB_DELIVERED) ? names[status] : "Unknown";
}

const char *errorMsg(StatusCode code) {
    static const char *const msgs[] = {
        "Success.", "NULL pointer error.", "Invalid input.", "Record not found.",
        "Duplicate job ID.", "Store is full.", "No records stored.", "File error."
    };
    return ((int)code >= OK && (int)code <= ERR_FILE) ? msgs[code] : "Unknown error.";
}
