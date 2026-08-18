#include <stdio.h>
#include <stdlib.h>

void cpuSchedulingFCFS() {
    int n, bt, wt = 0;
    printf("\n--- FCFS CPU Scheduling ---\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("P[%d] burst: ", i + 1);
        scanf("%d", &bt);
        printf("P[%d]\t%d\t\t%d\t\t%d\n", i + 1, bt, wt, wt + bt);
        wt += bt;
    }
}

void memoryAllocationFirstFit() {
    int nb, np, psize;
    printf("\n--- First-Fit Memory Allocation ---\n");
    printf("Enter block count: ");
    scanf("%d", &nb);

    int bsize[nb];
    for (int i = 0; i < nb; i++) {
        printf("Block %d size: ", i + 1);
        scanf("%d", &bsize[i]);
    }

    printf("Enter process count: ");
    scanf("%d", &np);

    printf("\nProcess No.\tProcess Size\tBlock No.\n");
    for (int i = 0; i < np; i++) {
        printf("Process %d size: ", i + 1);
        scanf("%d", &psize);

        int alloc = -1;
        for (int j = 0; j < nb; j++) {
            if (bsize[j] >= psize) {
                alloc = j + 1;
                bsize[j] -= psize;
                break;
            }
        }

        if (alloc != -1) {
            printf(" %d \t\t %d \t\t%d\n", i + 1, psize, alloc);
        } else {
            printf(" %d \t\t %d \t\tNot Allocated\n", i + 1, psize);
        }
    }
}

void pageReplacementFIFO() {
    int nf, np, page, pageFaults = 0, k = 0;
    printf("\n--- FIFO Page Replacement ---\n");
    printf("Enter frame count: ");
    scanf("%d", &nf);

    printf("Enter number of pages: ");
    scanf("%d", &np);

    int frames[nf];
    for (int i = 0; i < nf; i++) {
        frames[i] = -1;
    }

    printf("Enter page string: ");
    for (int i = 0; i < np; i++) {
        scanf("%d", &page);
        int avail = 0;

        for (int j = 0; j < nf; j++) {
            if (frames[j] == page) {
                avail = 1;
                break;
            }
        }

        if (!avail) {
            frames[k] = page;
            k = (k + 1) % nf;
            pageFaults++;
        }
    }
    printf("Total Page Faults: %d\n", pageFaults);
}

void diskSchedulingFCFS() {
    int n, head, req, total_seek = 0;
    printf("\n--- FCFS Disk Scheduling ---\n");
    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter request queue: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &req);
        total_seek += abs(req - head);
        head = req;
    }
    printf("Total Head Movements (Seek Time): %d\n", total_seek);
}

int main() {
    int choice; 
    while (1) {
        printf("\n====================================\n");
        printf("    OPERATING SYSTEM SIMULATOR\n");
        printf("====================================\n");
        printf("1. CPU Scheduling (FCFS)\n");
        printf("2. Memory Allocation (First-Fit)\n");
        printf("3. Page Replacement (FIFO)\n");
        printf("4. Disk Scheduling (FCFS)\n");
        printf("5. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: cpuSchedulingFCFS(); break;
            case 2: memoryAllocationFirstFit(); break;
            case 3: pageReplacementFIFO(); break;
            case 4: diskSchedulingFCFS(); break;
            case 5: exit(0);
            default: printf("Invalid selection!\n");
        }
    }
    return 0;
}