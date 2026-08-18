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
    int previous = head;
    int totalSeek = 0;

    sort(request, REQUESTS);

    printf("Initial Head Position: %d\n\n", head);
    printf("Request\tSeek Distance\n");

    // Service requests towards higher tracks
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

    // Jump to the beginning (track 0)
    totalSeek += DISK_SIZE;
    previous = 0;

    // Service remaining requests
    for (int i = 0; i < REQUESTS; i++)
    {
        if (request[i] < head)
        {
            printf("%d\t%d\n", request[i], abs(request[i] - previous));
            totalSeek += abs(request[i] - previous);
            previous = request[i];
        }
    }

    printf("\nTotal Seek Operations = %d\n", totalSeek);
    printf("Average Seek Length = %.2f\n", (float)totalSeek / REQUESTS);

    return 0;
}