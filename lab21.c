#include <stdio.h>
#include <stdlib.h>

#define REQUESTS 8
#define DISK_SIZE 199

void sort(int arr[], int n)
{
    int i, j, temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int request[REQUESTS] = {98, 183, 37, 122, 14, 124, 65, 67};
    int head = 53;
    int totalSeek = 0;
    int previous = head;

    sort(request, REQUESTS);

    printf("Initial Head Position: %d\n\n", head);
    printf("Request\tSeek Distance\n");

    // Move towards higher-numbered tracks first
    for (int i = 0; i < REQUESTS; i++)
    {
        if (request[i] >= head)
        {
            printf("%d\t%d\n", request[i], abs(request[i] - previous));
            totalSeek += abs(request[i] - previous);
            previous = request[i];
        }
    }

    // Move to the end of the disk
    totalSeek += abs(DISK_SIZE - previous);
    previous = DISK_SIZE;

    // Reverse direction
    for (int i = REQUESTS - 1; i >= 0; i--)
    {
        if (request[i] < head)
        {
            printf("%d\t%d\n", request[i], abs(previous - request[i]));
            totalSeek += abs(previous - request[i]);
            previous = request[i];
        }
    }

    printf("\nTotal Seek Operations = %d\n", totalSeek);
    printf("Average Seek Length = %.2f\n", (float)totalSeek / REQUESTS);

    return 0;
}