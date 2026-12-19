#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "job_card.h"

#define DATA_FILE "data/sample_data.txt"
#define MAX_LINE_LEN 256

#ifdef __cplusplus
extern "C" {
#endif

//Saves all job cards in pipe-delimited format to path. 
StatusCode saveToFile(const JobStore *store, const char *path);

// Loads job cards from path into store (skips blank and '#' lines). 
StatusCode loadFromFile(JobStore *store, const char *path);

#ifdef __cplusplus
}
#endif

#endif // FILE_HANDLER_H 
