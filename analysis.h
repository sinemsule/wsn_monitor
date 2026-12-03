#ifndef ANALYSIS_H
#define ANALYSIS_H
#include "common.h"

/* Battery % = (V - 3.00) / (4.20 - 3.00) x 100, limited to 0..100 (R3). */
double battery_percent(double battery_V);

/* Packet loss % = (sent - received) / sent x 100 (R4). sent >= 1. */
double loss_percent(int sent, int received);

/* Fills battery_pct and loss_pct of every record. */
void analyse_records(NodeRecord recs[], int count);

/* Total lost packets / total sent packets x 100 (R7). */
double overall_loss_percent(const NodeRecord recs[], int count);

/* Index of the highest loss %, the first one if equal (R7).
   Returns -1 if count is 0. */
int worst_record_index(const NodeRecord recs[], int count);

#endif