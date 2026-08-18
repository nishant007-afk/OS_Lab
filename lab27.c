#include <stdio.h>
#include <sys/stat.h>

int main()
{
    struct stat fileStat;

    // Display current permissions
    if (stat("source.txt", &fileStat) == -1)
    {
        printf("File not found.\n");
        return 1;
    }

    printf("Current Permissions: %o\n", fileStat.st_mode & 0777);

    // Change permissions to 644 (rw-r--r--)
    if (chmod("source.txt", 0755) == 0)
        printf("Permissions changed successfully.\n");
    else
    {
        printf("Failed to change permissions.\n");
        return 1;
    }

    // Display updated permissions
    stat("source.txt", &fileStat);
    printf("Updated Permissions: %o\n", fileStat.st_mode & 0777);

    return 0;
}