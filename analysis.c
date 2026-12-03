#include "analysis.h"

#define BATTERY_EMPTY_V 3.00
#define BATTERY_FULL_V  4.20

double battery_percent(double battery_V)
{
    double p = (battery_V - BATTERY_EMPTY_V) /
               (BATTERY_FULL_V - BATTERY_EMPTY_V) * 100.0;
    if (p < 0.0)   p = 0.0;
    if (p > 100.0) p = 100.0;
    return p;
}

double loss_percent(int sent, int received)
{
    return (double)(sent - received) / (double)sent * 100.0;
}

void analyse_records(NodeRecord recs[], int count)
{
    int i;
    for (i = 0; i < count; i++) {
        recs[i].battery_pct = battery_percent(recs[i].battery_V);
        recs[i].loss_pct    = loss_percent(recs[i].sent, recs[i].received);
    }
}

double overall_loss_percent(const NodeRecord recs[], int count)
{
    long total_sent = 0, total_lost = 0;
    int i;
    for (i = 0; i < count; i++) {
        total_sent += recs[i].sent;
        total_lost += recs[i].sent - recs[i].received;
    }
    if (total_sent <= 0) return 0.0;
    return (double)total_lost / (double)total_sent * 100.0;
}

int worst_record_index(const NodeRecord recs[], int count)
{
    int i, worst = 0;
    if (count <= 0) return -1;
    for (i = 1; i < count; i++)
        if (recs[i].loss_pct > recs[worst].loss_pct + EPS)
            worst = i;
    return worst;
}