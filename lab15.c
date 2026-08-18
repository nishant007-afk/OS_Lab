#include <stdio.h>

#define BLOCKS 5
#define PROCESSES 4

void firstFit(int blockSize[], int processSize[])
{
    int allocation[PROCESSES];
    int tempBlock[BLOCKS];

    for (int i = 0; i < BLOCKS; i++)
        tempBlock[i] = blockSize[i];

    for (int i = 0; i < PROCESSES; i++)
        allocation[i] = -1;

    for (int i = 0; i < PROCESSES; i++)
    {
        for (int j = 0; j < BLOCKS; j++)
        {
            if (tempBlock[j] >= processSize[i])
            {
                allocation[i] = j;
                tempBlock[j] -= processSize[i];
                break;
            }
        }
    }

    printf("\n===== First Fit =====\n");
    printf("Process\tSize\tBlock\n");

    for (int i = 0; i < PROCESSES; i++)
    {
        printf("P%d\t%d\t", i + 1, processSize[i]);

        if (allocation[i] != -1)
            printf("%d\n", allocation[i] + 1);
        else
            printf("Not Allocated\n");
    }
}

void bestFit(int blockSize[], int processSize[])
{
    int allocation[PROCESSES];
    int tempBlock[BLOCKS];

    for (int i = 0; i < BLOCKS; i++)
        tempBlock[i] = blockSize[i];

    for (int i = 0; i < PROCESSES; i++)
        allocation[i] = -1;

    for (int i = 0; i < PROCESSES; i++)
    {
        int best = -1;

        for (int j = 0; j < BLOCKS; j++)
        {
            if (tempBlock[j] >= processSize[i])
            {
                if (best == -1 || tempBlock[j] < tempBlock[best])
                    best = j;
            }
        }

        if (best != -1)
        {
            allocation[i] = best;
            tempBlock[best] -= processSize[i];
        }
    }

    printf("\n===== Best Fit =====\n");
    printf("Process\tSize\tBlock\n");

    for (int i = 0; i < PROCESSES; i++)
    {
        printf("P%d\t%d\t", i + 1, processSize[i]);

        if (allocation[i] != -1)
            printf("%d\n", allocation[i] + 1);
        else
            printf("Not Allocated\n");
    }
}

void worstFit(int blockSize[], int processSize[])
{
    int allocation[PROCESSES];
    int tempBlock[BLOCKS];

    for (int i = 0; i < BLOCKS; i++)
        tempBlock[i] = blockSize[i];

    for (int i = 0; i < PROCESSES; i++)
        allocation[i] = -1;

    for (int i = 0; i < PROCESSES; i++)
    {
        int worst = -1;

        for (int j = 0; j < BLOCKS; j++)
        {
            if (tempBlock[j] >= processSize[i])
            {
                if (worst == -1 || tempBlock[j] > tempBlock[worst])
                    worst = j;
            }
        }

        if (worst != -1)
        {
            allocation[i] = worst;
            tempBlock[worst] -= processSize[i];
        }
    }

    printf("\n===== Worst Fit =====\n");
    printf("Process\tSize\tBlock\n");

    for (int i = 0; i < PROCESSES; i++)
    {
        printf("P%d\t%d\t", i + 1, processSize[i]);

        if (allocation[i] != -1)
            printf("%d\n", allocation[i] + 1);
        else
            printf("Not Allocated\n");
    }
}

int main()
{
    int blockSize[BLOCKS] = {100, 500, 200, 300, 600};
    int processSize[PROCESSES] = {212, 417, 112, 426};

    printf("Memory Blocks: ");
    for (int i = 0; i < BLOCKS; i++)
        printf("%d ", blockSize[i]);

    printf("\n");

    printf("Processes: ");
    for (int i = 0; i < PROCESSES; i++)
        printf("%d ", processSize[i]);

    printf("\n");

    firstFit(blockSize, processSize);
    bestFit(blockSize, processSize);
    worstFit(blockSize, processSize);

    return 0;
}