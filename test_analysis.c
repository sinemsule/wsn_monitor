#include <stdio.h>
#include <math.h>
#include "input.h"
#include "analysis.h"

static int fails = 0;

static void check(const char *name, double got, double expected)
{
    int ok = fabs(got - expected) < 0.005;   /* 2 decimals */
    printf("%-32s got %8.4f  expected %8.2f  %s\n",
           name, got, expected, ok ? "PASS" : "FAIL");
    if (!ok) fails++;
}

int main(int argc, char *argv[])
{
    static NodeRecord r[MAX_RECORDS];
    int n, i;

    /* Part 1: single formulas (hand calculations, no file needed) */
    check("battery 4.10 V",            battery_percent(4.10), 91.67);
    check("battery 4.20 V (full)",     battery_percent(4.20), 100.00);
    check("battery 3.00 V (empty)",    battery_percent(3.00), 0.00);
    check("battery 3.36 V (30 %)",     battery_percent(3.36), 30.00);
    check("battery 3.12 V (10 %)",     battery_percent(3.12), 10.00);
    check("battery 4.30 V (clamp 100)",battery_percent(4.30), 100.00);
    check("battery 2.50 V (clamp 0)",  battery_percent(2.50), 0.00);
    check("loss 100 sent 98 recv",     loss_percent(100, 98), 2.00);
    check("loss 10 sent 8 recv",       loss_percent(10, 8), 20.00);
    check("loss 10 sent 5 recv",       loss_percent(10, 5), 50.00);
    check("loss 10 sent 10 recv",      loss_percent(10, 10), 0.00);
    check("loss 10 sent 0 recv",       loss_percent(10, 0), 100.00);
    check("loss 1 sent 0 recv",        loss_percent(1, 0), 100.00);

    /* Part 2: a CSV file (optional argument) */
    if (argc >= 2) {
        if (read_records(argv[1], r, &n) != 0) return 1;
        analyse_records(r, n);
        for (i = 0; i < n; i++)
            printf("%d,%s,%.2f,%.2f,%.2f\n", r[i].round, r[i].node,
                   r[i].battery_V, r[i].battery_pct, r[i].loss_pct);
        printf("overall_loss=%.2f\n", overall_loss_percent(r, n));
        i = worst_record_index(r, n);
        printf("worst=%s round %d loss %.2f\n", r[i].node, r[i].round, r[i].loss_pct);
    }
    printf("%s (%d failed)\n", fails ? "SOME TESTS FAILED" : "ALL FORMULA TESTS PASSED", fails);
    return fails ? 1 : 0;
}