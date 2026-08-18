#include <stdio.h>

#define P 5
#define R 3

int main()
{
    int i, j, k;

    // Allocation Matrix
    int allocation[P][R] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    // Maximum Matrix
    int maximum[P][R] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };

    // Available Resources
    int available[R] = {3, 3, 2};

    int need[P][R];

    // Calculate Need Matrix
    for (i = 0; i < P; i++)
    {
        for (j = 0; j < R; j++)
        {
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    int finish[P] = {0};
    int safeSequence[P];
    int work[R];

    for (i = 0; i < R; i++)
        work[i] = available[i];

    int count = 0;

    while (count < P)
    {
        int found = 0;

        for (i = 0; i < P; i++)
        {
            if (finish[i] == 0)
            {
                for (j = 0; j < R; j++)
                {
                    if (need[i][j] > work[j])
                        break;
                }

                if (j == R)
                {
                    for (k = 0; k < R; k++)
                        work[k] += allocation[i][k];

                    safeSequence[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (!found)
        {
            printf("System is NOT in a safe state.\n");
            return 0;
        }
    }

    printf("System is in a SAFE state.\n");
    printf("Safe Sequence: ");

    for (i = 0; i < P; i++)
    {
        printf("P%d", safeSequence[i]);

        if (i != P - 1)
            printf(" -> ");
    }

    printf("\n");

    return 0;
}