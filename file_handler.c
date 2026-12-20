#include "file_handler.h"

#include <stdio.h>
#include <string.h>

StatusCode saveToFile(const JobStore *store, const char *path) {
    if (store == NULL || path == NULL || path[0] == '\0') {
        return ERR_NULL;
    }
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        return ERR_FILE;
    }

    int ok = fprintf(fp, "# id|reg|customer|odoKm|lastOdoKm|parts|labor|status|paid\n") >= 0;
    for (int i = 0; ok && i < store->count; i++) {
        const JobCard *c = &store->list[i];
        ok = fprintf(fp, "%d|%s|%s|%d|%d|%.2f|%.2f|%d|%d\n",
                     c->id, c->reg, c->customer, c->odoKm, c->lastOdoKm,
                     c->partsCost, c->laborCost, (int)c->status, c->isPaid) >= 0;
    }
    return (fclose(fp) == 0 && ok) ? OK : ERR_FILE;
}

StatusCode loadFromFile(JobStore *store, const char *path) {
    if (store == NULL || path == NULL || path[0] == '\0') {
        return ERR_NULL;
    }
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return ERR_FILE;
    }

    JobStore temp;
    initStore(&temp);
    char line[MAX_LINE_LEN];
    StatusCode result = OK;

    while (fgets(line, (int)sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        if (len == sizeof(line) - 1 && line[len - 1] != '\n') {
            result = ERR_INVALID;
            break;
        }
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0 || line[0] == '#') {
            continue;
        }

        JobCard c;
        memset(&c, 0, sizeof(c));
        int st = 0;
        int end = 0;
        // %n ensures no trailing garbage follows the 9th field. 
        int n = sscanf(line, "%d|%15[^|]|%39[^|]|%d|%d|%lf|%lf|%d|%d%n",
                       &c.id, c.reg, c.customer, &c.odoKm, &c.lastOdoKm,
                       &c.partsCost, &c.laborCost, &st, &c.isPaid, &end);
        c.status = (JobStatus)st;
        if (n != 9 || line[end] != '\0') {
            result = ERR_INVALID;
            break;
        }
        result = addCard(&temp, &c);
        if (result != OK) {
            break;
        }
    }

    if (result == OK && ferror(fp)) {
        result = ERR_FILE;
    }
    if (fclose(fp) != 0 && result == OK) {
        result = ERR_FILE;
    }
    if (result == OK) {
        *store = temp;
    }
    return result;
}
