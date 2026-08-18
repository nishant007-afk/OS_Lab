#include <stdio.h>
#include <stdlib.h>

#define REQUESTS 8

int main()
{
    int request[REQUESTS] = {98, 183, 37, 122, 14, 124, 65, 67};
    int visited[REQUESTS] = {0};

    int head = 53;
    int totalSeek = 0;

    printf("Initial Head Position: %d\n\n", head);
    printf("Request\tSeek Distance\n");

    for (int i = 0; i < REQUESTS; i++)
    {
        int minDistance = 1000000;
        int index = -1;

        for (int j = 0; j < REQUESTS; j++)
        {
            if (!visited[j])
            {
                int distance = abs(request[j] - head);

                if (distance < minDistance)
                {
                    minDistance = distance;
                    index = j;
                }
            }
        }

        visited[index] = 1;

        printf("%d\t%d\n", request[index], minDistance);

        totalSeek += minDistance;
        head = request[index];
    }

    printf("\nTotal Seek Operations = %d\n", totalSeek);
    printf("Average Seek Length = %.2f\n", (float)totalSeek / REQUESTS);

    return 0;
}