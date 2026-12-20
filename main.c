#include "billing.h"
#include "file_handler.h"
#include "job_card.h"

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 64
#define LINE_SEP "-------------------------------------------------------------------------------------------\n"

// Reads one line safely via fgets and strips trailing newline/overflow. 
static int readLine(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Discard overflow characters on the same line. 
        }
    }
    return 1;
}

static int readInt(const char *prompt, int min, int max, int *out) {
    char buf[BUF_SIZE];
    while (readLine(prompt, buf, sizeof(buf))) {
        char *end = NULL;
        errno = 0;
        long val = strtol(buf, &end, 10);
        if (buf[0] != '\0' && errno != ERANGE && *end == '\0' && val >= min && val <= max) {
            *out = (int)val;
            return 1;
        }
        printf("  [!] Please enter an integer between %d and %d.\n", min, max);
    }
    return 0;
}

static int readDouble(const char *prompt, double min, double max, double *out) {
    char buf[BUF_SIZE];
    while (readLine(prompt, buf, sizeof(buf))) {
        char *end = NULL;
        errno = 0;
        double val = strtod(buf, &end);
        if (buf[0] != '\0' && errno != ERANGE && *end == '\0'
            && isfinite(val) && val >= min && val <= max) {
            *out = val;
            return 1;
        }
        printf("  [!] Please enter a number between %.0f and %.0f.\n", min, max);
    }
    return 0;
}

static void printResult(StatusCode st) {
    printf("  [%s] %s\n", st == OK ? "OK" : "ERROR", errorMsg(st));
}

static void printTableHeader(void) {
    printf(LINE_SEP);
    printf("%-5s %-11s %-18s %7s %-11s %-4s %9s %-18s\n",
           "ID", "Reg No", "Customer", "Odo(km)", "Status", "Paid", "Bill(Rs)", "Service (km left)");
    printf(LINE_SEP);
}

static void printCardRow(const JobCard *c) {
    double bill = 0.0;
    int kmLeft = 0;
    MaintStatus ms = MAINT_OK;
    if (calculateBill(c, &bill) != OK || getMaintStatus(c, &kmLeft, &ms) != OK) {
        return;
    }
    printf("%-5d %-11s %-18.18s %7d %-11s %-4s %9.2f %-8s (%d km)\n",
           c->id, c->reg, c->customer, c->odoKm, statusName(c->status),
           c->isPaid ? "Yes" : "No", bill, maintName(ms), kmLeft);
}

static void showMenu(void) {
    printf("\n+========================================================+\n");
    printf("|      TWO-WHEELER SERVICE BAY TRACKER  (MAIN MENU)      |\n");
    printf("+========================================================+\n");
    printf("|  1. Add New Job Card         5. Delete Job Card        |\n");
    printf("|  2. List All Job Cards       6. Service Bay Summary    |\n");
    printf("|  3. Search Job Card by ID    7. Update Payment Status  |\n");
    printf("|  4. Update Job Status        8. Overdue Service Alerts |\n");
    printf("|  0. Save & Exit                                        |\n");
    printf("+========================================================+\n");
}

static void addFlow(JobStore *s) {
    JobCard c;
    memset(&c, 0, sizeof(c));
    c.id = s->nextId;
    c.status = JOB_OPEN;
    printf("\n--- New Job Card #%d ---\n", c.id);
    if (!readLine("  Reg No (6-12 alnum) : ", c.reg, sizeof(c.reg))
        || !readLine("  Customer Name       : ", c.customer, sizeof(c.customer))
        || !readInt("  Current Odo (km)    : ", 0, MAX_ODO, &c.odoKm)
        || !readInt("  Last Service Odo    : ", 0, c.odoKm, &c.lastOdoKm)
        || !readDouble("  Parts Cost (Rs)     : ", 0.0, MAX_PARTS_COST, &c.partsCost)
        || !readDouble("  Labor Cost (Rs)     : ", 0.0, MAX_LABOR_COST, &c.laborCost)
        || !readInt("  Paid? (0=No, 1=Yes) : ", 0, 1, &c.isPaid)) {
        return;
    }
    printResult(addCard(s, &c));
}

static void overdueFlow(const JobStore *s) {
    int idx[MAX_RECORDS];
    int found = filterOverdue(s, idx, MAX_RECORDS);
    printf("\n=== Overdue Service Alerts (%d) ===\n", found);
    if (found == 0) {
        printf("  [OK] No vehicles are overdue for service.\n");
        return;
    }
    printTableHeader();
    for (int i = 0; i < found; i++) {
        printCardRow(&s->list[idx[i]]);
    }
    printf(LINE_SEP);
}

static void summaryFlow(const JobStore *s) {
    double paid = 0.0;
    double unpaid = 0.0;
    int counts[3] = {0, 0, 0};
    if (calculateRevenue(s, &paid, &unpaid) != OK) {
        printf("  [ERROR] Could not compute revenue.\n");
        return;
    }
    for (int i = 0; i < s->count; i++) {
        int km = 0;
        MaintStatus ms = MAINT_OK;
        if (getMaintStatus(&s->list[i], &km, &ms) == OK) {
            counts[ms]++;
        }
    }
    printf("\n+------------------------------------------+\n");
    printf("|           SERVICE BAY SUMMARY            |\n");
    printf("+------------------------------------------+\n");
    printf("|  Total Job Cards       : %14d  |\n", s->count);
    printf("|  Paid Revenue (inclGST): Rs. %10.2f  |\n", paid);
    printf("|  Pending Revenue       : Rs. %10.2f  |\n", unpaid);
    printf("|  Total Billed          : Rs. %10.2f  |\n", paid + unpaid);
    printf("+------------------------------------------+\n");
    printf("|  Service OK            : %14d  |\n", counts[MAINT_OK]);
    printf("|  Service Due Soon      : %14d  |\n", counts[MAINT_DUE_SOON]);
    printf("|  Service Overdue       : %14d  |\n", counts[MAINT_OVERDUE]);
    printf("+------------------------------------------+\n");
}

int main(void) {
    JobStore store;
    if (initStore(&store) != OK) {
        return 1;
    }

    StatusCode st = loadFromFile(&store, DATA_FILE);
    if (st == OK) {
        printf("  [OK] Loaded %d job card(s) from %s.\n", store.count, DATA_FILE);
    } else {
        printf("  [!] Starting with an empty store.\n");
    }

    int choice = 0;
    while (1) {
        showMenu();
        if (!readInt("Select option (0-8): ", 0, 8, &choice) || choice == 0) {
            break;
        }
        int id = 0;
        int val = 0;
        if (choice == 1) {
            addFlow(&store);
        } else if (choice == 2) {
            if (store.count == 0) {
                printf("  [!] No job cards stored.\n");
            } else {
                printf("\n=== All Job Cards (%d) ===\n", store.count);
                printTableHeader();
                for (int i = 0; i < store.count; i++) {
                    printCardRow(&store.list[i]);
                }
                printf(LINE_SEP);
            }
        } else if (choice == 3 && readInt("  Enter Job ID: ", 1, MAX_RECORDS * 1000, &id)) {
            int idx = findById(&store, id);
            if (idx == -1) {
                printResult(ERR_NOT_FOUND);
            } else {
                printTableHeader();
                printCardRow(&store.list[idx]);
                printf(LINE_SEP);
            }
        } else if (choice == 4 && readInt("  Enter Job ID: ", 1, MAX_RECORDS * 1000, &id)
                   && readInt("  Status (0=Open, 1=Prog, 2=Done, 3=Deliv): ", 0, 3, &val)) {
            printResult(updateStatus(&store, id, (JobStatus)val));
        } else if (choice == 5 && readInt("  Enter Job ID to delete: ", 1, MAX_RECORDS * 1000, &id)) {
            printResult(deleteCard(&store, id));
        } else if (choice == 6) {
            summaryFlow(&store);
        } else if (choice == 7 && readInt("  Enter Job ID: ", 1, MAX_RECORDS * 1000, &id)
                   && readInt("  Payment (0=Unpaid, 1=Paid): ", 0, 1, &val)) {
            printResult(updatePayment(&store, id, val));
        } else if (choice == 8) {
            overdueFlow(&store);
        }
    }

    st = saveToFile(&store, DATA_FILE);
    printResult(st);
    printf("Goodbye!\n");
    return st == OK ? 0 : 1;
}
