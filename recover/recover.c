#include <stdio.h>
#include <stdlib.h>

// Number of bytes to read at a time
const int BLOCK_SIZE = 512;

int main(int argc, char *argv[])
{
    // accept single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILENAME\n");
        return 1;
    }
    // open memory card
    FILE *corrFile = fopen(argv[1], "r");
    if (corrFile == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // loop: read 512 bytes into buffer
        // if start new jpg
            // if first jpg save it with name and close
            // else
        // else
            // if already found jpg
    bool fileEnded = false;
    FILE *img;

    // count how many jpg found till now
    int recoveredJPG = 0;

    while(!fileEnded)
    {
        unsigned char buffer[BLOCK_SIZE];
        int readBytes = fread(buffer, BLOCK_SIZE, 1, corrFile);

        // check if card ended
        if(readBytes != 1)
        {
            fileEnded = true;
        }

        char filename[8];

        bool newImage = false;

        // if(img != NULL)
        // {
        //     fclose(img);
        // }
        printf("to check new jpg\n");

        if(buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            if(newImage = false)
            {
                fclose(img);
            }

            newImage = true;

            printf("new jpg\n");
            recoveredJPG++;
            sprintf(filename, "%03i.jpg", recoveredJPG);
            img = fopen(filename, "w");
            if(img != NULL)
            {
                printf("img null?\n");
                fwrite(buffer, BLOCK_SIZE, 1, img);
            }
        } else
        {
            if(img != NULL)
            {
                fwrite(buffer, BLOCK_SIZE, 1, img);
            }
        }
    }
    // close ramaining files
    fclose(corrFile);
}
