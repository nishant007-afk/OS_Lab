#include <stdio.h>

int main() {
    int n = 4;
    int bt[] = {5, 4, 2, 1};
    int rt[4];
    int wt[4] = {0};
    int tat[4];
    int tq = 2;
    int time = 0;
    int completed = 0;

    for (int i = 0; i < n; i++)
        rt[i] = bt[i];

    while (completed != n) {
        int done = 1;

        for (int i = 0; i < n; i++) {
            if (rt[i] > 0) {
                done = 0;

                if (rt[i] > tq) {
                    time += tq;
                    rt[i] -= tq;
                } else {
                    time += rt[i];
                    wt[i] = time - bt[i];
                    rt[i] = 0;
                    completed++;
                }
            }
        }

        if (done)
            break;
    }

    float avgWT = 0, avgTAT = 0;

    printf("Process\tBurst\tWaiting\tTurnaround\n");

    for (int i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        avgWT += wt[i];
        avgTAT += tat[i];

        printf("P%d\t%d\t%d\t%d\n",
               i + 1, bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);

    return 0;
}