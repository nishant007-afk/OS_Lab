#include <stdio.h>

#define FRAMES 3
#define PAGES 13

int main()
{
    int pages[PAGES] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    int frame[FRAMES];
    int pointer = 0;
    int pageFaults = 0;

    for (int i = 0; i < FRAMES; i++)
        frame[i] = -1;

    printf("Reference String:\n");
    for (int i = 0; i < PAGES; i++)
        printf("%d ", pages[i]);

    printf("\n\n");

    printf("Page\tFrames\n");

    for (int i = 0; i < PAGES; i++)
    {
        int found = 0;

        for (int j = 0; j < FRAMES; j++)
        {
            if (frame[j] == pages[i])
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            frame[pointer] = pages[i];
            pointer = (pointer + 1) % FRAMES;
            pageFaults++;
        }

        printf("%d\t", pages[i]);

        for (int j = 0; j < FRAMES; j++)
        {
            if (frame[j] == -1)
                printf("- ");
            else
                printf("%d ", frame[j]);
        }

        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", pageFaults);

    return 0;
}