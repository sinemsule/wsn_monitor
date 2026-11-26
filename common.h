#ifndef COMMON_H
#define COMMON_H

#define MAX_RECORDS   1000
#define MAX_ROUNDS    1000
#define NODE_NAME_MAX 15
#define EPS           0.0001

typedef enum { STATUS_OK, STATUS_WEAK, STATUS_CRITICAL } Status;

typedef struct {
    int    round;
    char   node[NODE_NAME_MAX + 1];
    double battery_V;
    double rssi_dBm;
    int    sent;
    int    received;
    double battery_pct;   /* Module 2 */
    double loss_pct;      /* Module 2 */
    Status status;        /* Module 3 */
} NodeRecord;

typedef struct {
    int    round;
    int    nodes;
    int    ok_nodes;
    double ok_pct;
    int    network_ok;    /* 1 = NETWORK_OK, 0 = NETWORK_ALERT */
} RoundResult;

#endif