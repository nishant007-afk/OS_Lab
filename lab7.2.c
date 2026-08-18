#include <stdio.h>
#include <limits.h>

int main() {
    int n = 4;
    int bt[] = {6, 8, 7, 3};
    int at[] = {0, 1, 2, 3};
    int rt[4], wt[4], tat[4], ct[4];
    int completed = 0, currentTime = 0;
    int shortest, minRemaining;

    for (int i = 0; i < n; i++)
        rt[i] = bt[i];

    while (completed != n) {
        shortest = -1;
        minRemaining = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (at[i] <= currentTime && rt[i] > 0 && rt[i] < minRemaining) {
                minRemaining = rt[i];
                shortest = i;
            }
        }

        if (shortest == -1) {
            currentTime++;
            continue;
        }

        rt[shortest]--;
        currentTime++;

        if (rt[shortest] == 0) {
            completed++;
            ct[shortest] = currentTime;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];
        }
    }

    float avgWT = 0, avgTAT = 0;

    printf("Process\tArrival\tBurst\tWaiting\tTurnaround\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], wt[i], tat[i]);

        avgWT += wt[i];
        avgTAT += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);

    return 0;
}