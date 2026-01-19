#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Use case recover <memory card>");
        return 1;
    }

    // The main recovering file
    FILE *card = fopen(argv[1], "r");

    // A null file pointer to use it on afterwards
    FILE *img = NULL;

    // Total number of recovered jpeg file count
    int file_count = 0;

    // Variable made to store recovered files name
    char filename[8];

    // Buffer variable
    uint8_t buffer[512];

    while (fread(buffer, 1, 512, card) == 512)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff)
        {
            // If an image is opened closing it
            if (img != NULL)
            {
                fclose(img);
            }

            // Writing the file name on filename variable
            sprintf(filename, "%03i.jpg", file_count++);

            // Creating a new image file with the filename
            img = fopen(filename, "w");

            // If by any chance there is an error creating the file program stops
            if (img == NULL)
            {
                fprintf(stderr, "Could not create file %s.\n", filename);
                fclose(card);
                return 1;
            }

            // Writing the buffer into image
            fwrite(buffer, 1, 512, img);
        }
        else if (img != NULL)
        {
            // Continue writing the data block to the current file
            fwrite(buffer, 1, 512, img);
        }
    }

    // Closing the last recovery image file
    if (img != NULL)
    {
        fclose(img);
    }

    // Closing the main recovery file
    fclose(card);
}
