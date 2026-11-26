#include <stdio.h>
#include "input.h"

int main(int argc, char *argv[])
{
    static NodeRecord r[MAX_RECORDS];
    int n, i;
    if (argc < 2) return 2;
    if (read_records(argv[1], r, &n) != 0) return 1;
    for (i = 0; i < n; i++)
        printf("%d %s %.2f %.2f %d %d\n", r[i].round, r[i].node,
               r[i].battery_V, r[i].rssi_dBm, r[i].sent, r[i].received);
    printf("count=%d\n", n);
    return 0;
}