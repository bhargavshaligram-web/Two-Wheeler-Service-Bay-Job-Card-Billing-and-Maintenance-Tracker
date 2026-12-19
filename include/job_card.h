#ifndef JOB_CARD_H
#define JOB_CARD_H

#define MAX_RECORDS 100
#define MAX_REG 16
#define MAX_NAME 40
#define MIN_REG_LEN 6
#define MAX_REG_LEN 12
#define MAX_ODO 500000
#define MAX_PARTS_COST 100000.0
#define MAX_LABOR_COST 50000.0

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    OK = 0,
    ERR_NULL = 1,
    ERR_INVALID = 2,
    ERR_NOT_FOUND = 3,
    ERR_DUP = 4,
    ERR_FULL = 5,
    ERR_EMPTY = 6,
    ERR_FILE = 7
} StatusCode;

typedef enum {
    JOB_OPEN = 0,
    JOB_IN_PROGRESS = 1,
    JOB_COMPLETED = 2,
    JOB_DELIVERED = 3
} JobStatus;

typedef struct {
    int id;
    char reg[MAX_REG];
    char customer[MAX_NAME];
    int odoKm;
    int lastOdoKm;
    double partsCost;
    double laborCost;
    JobStatus status;
    int isPaid;
} JobCard;

typedef struct {
    JobCard list[MAX_RECORDS];
    int count;
    int nextId;
} JobStore;

// Initializes store to empty with nextId = 1. 
StatusCode initStore(JobStore *store);

// Returns 1 if reg has 6..12 ASCII alphanumeric chars, else 0. 
int isValidReg(const char *reg);

// Validates all fields of card; returns OK or ERR_NULL/ERR_INVALID.
StatusCode isValidCard(const JobCard *card);

// Validates, uppercases reg, rejects duplicate ID, and appends card. 
StatusCode addCard(JobStore *store, const JobCard *card);

// Returns array index of job id, or -1 if missing/invalid.
int findById(const JobStore *store, int id);

// Updates status for job id. */
StatusCode updateStatus(JobStore *store, int id, JobStatus newStatus);

// Updates payment flag (0 = unpaid, 1 = paid) for job id. 
StatusCode updatePayment(JobStore *store, int id, int isPaid);

// Deletes job id and shifts remaining records left.
StatusCode deleteCard(JobStore *store, int id);

// Returns readable labels for enums.
const char *statusName(JobStatus status);
const char *errorMsg(StatusCode code);

#ifdef __cplusplus
}
#endif

#endif // JOB_CARD_H 
