#ifndef INPUT_H
#define INPUT_H
#include "common.h"

/* Returns 0 on success, 1 on error (message already printed). */
int read_records(const char *path, NodeRecord recs[], int *count);

#endif