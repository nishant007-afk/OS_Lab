#include <stdio.h>
#include <stdlib.h>

int main()
{
    FILE *fp, *copyfp;
    char ch;

    // Create and write to file
    fp = fopen("source.txt", "w");

    if (fp == NULL)
    {
        printf("Error creating file.\n");
        return 1;
    }

    fprintf(fp, "Operating System Lab\n");
    fprintf(fp, "Basic File Operations\n");

    fclose(fp);

    // Append to file
    fp = fopen("source.txt", "a");

    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    fprintf(fp, "Append Operation Successful.\n");

    fclose(fp);

    // Read file
    fp = fopen("source.txt", "r");

    if (fp == NULL)
    {
        printf("Error reading file.\n");
        return 1;
    }

    printf("Contents of source.txt:\n\n");

    while ((ch = fgetc(fp)) != EOF)
        putchar(ch);

    fclose(fp);

    // Copy file
    fp = fopen("source.txt", "r");
    copyfp = fopen("copy.txt", "w");

    if (fp == NULL || copyfp == NULL)
    {
        printf("Error copying file.\n");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF)
        fputc(ch, copyfp);

    fclose(fp);
    fclose(copyfp);

    printf("\nFile copied successfully to copy.txt\n");

    return 0;
}