#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include "input.h"

#define FIELDS 6
#define LINE_MAX_LEN 256

static int parse_int(const char *s, int *out)
{
    char *end; long v;
    if (*s == '\0') return 0;
    errno = 0;
    v = strtol(s, &end, 10);
    if (*end != '\0' || errno != 0 || v > INT_MAX || v < INT_MIN) return 0;
    *out = (int)v;
    return 1;
}

static int parse_double(const char *s, double *out)
{
    char *end; double v;
    if (*s == '\0') return 0;
    errno = 0;
    v = strtod(s, &end);
    if (*end != '\0' || errno != 0 || !isfinite(v)) return 0;
    *out = v;
    return 1;
}

/* Splits on commas. Returns 1 only if exactly n fields. */
static int split_fields(char *line, char *f[], int n)
{
    int i = 0;
    char *p;
    f[i++] = line;
    for (p = line; *p; p++) {
        if (*p == ',') {
            if (i >= n) return 0;
            *p = '\0';
            f[i++] = p + 1;
        }
    }
    return i == n;
}

/* Parses and validates one line (R2). Returns 1 if valid. */
static int parse_record(char *line, int prev_round, NodeRecord *r)
{
    char *f[FIELDS];
    size_t len;

    line[strcspn(line, "\r\n")] = '\0';
    if (!split_fields(line, f, FIELDS)) return 0;

    if (!parse_int(f[0], &r->round)) return 0;
    len = strlen(f[1]);
    if (len < 1 || len > NODE_NAME_MAX) return 0;
    strcpy(r->node, f[1]);
    if (!parse_double(f[2], &r->battery_V)) return 0;
    if (!parse_double(f[3], &r->rssi_dBm))  return 0;
    if (!parse_int(f[4], &r->sent))     return 0;
    if (!parse_int(f[5], &r->received)) return 0;

    if (r->round < 1 || r->round < prev_round)                  return 0;
    if (r->battery_V < 2.50 - EPS || r->battery_V > 4.30 + EPS) return 0;
    if (r->rssi_dBm < -120.0 - EPS || r->rssi_dBm > 0.0 + EPS)  return 0;
    if (r->sent < 1)                                            return 0;
    if (r->received < 0 || r->received > r->sent)               return 0;
    return 1;
}

int read_records(const char *path, NodeRecord recs[], int *count)
{
    char line[LINE_MAX_LEN];
    int line_no = 1, prev_round = 1;
    FILE *fp = fopen(path, "r");

    *count = 0;
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open input file\n");
        return 1;
    }
    if (fgets(line, sizeof line, fp) == NULL) {   /* header = line 1 */
        fprintf(stderr, "ERROR: empty input file\n");
        fclose(fp);
        return 1;
    }
    while (fgets(line, sizeof line, fp) != NULL) {
        line_no++;
        if (*count >= MAX_RECORDS ||
            !parse_record(line, prev_round, &recs[*count])) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
            fclose(fp);
            return 1;
        }
        prev_round = recs[*count].round;
        (*count)++;
    }
    fclose(fp);
    return 0;
}