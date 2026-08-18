#include <stdio.h>
#include <stdlib.h>

#define REQUESTS 8

int main()
{
    int request[REQUESTS] = {98, 183, 37, 122, 14, 124, 65, 67};
    int head = 53;
    int totalSeek = 0;

    printf("Initial Head Position: %d\n\n", head);

    printf("Request\tSeek Distance\n");

    for (int i = 0; i < REQUESTS; i++)
    {
        int seek = abs(request[i] - head);

        printf("%d\t%d\n", request[i], seek);

        totalSeek += seek;
        head = request[i];
    }

    printf("\nTotal Seek Operations = %d\n", totalSeek);
    printf("Average Seek Length = %.2f\n", (float)totalSeek / REQUESTS);

    return 0;
}