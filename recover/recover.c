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
    int fileEnded = 0;
    FILE *img;

    // count how many jpg found till now
    int recoveredJPG = 0;
    // controller for new images
    int newImage = 0;

    while(!fileEnded)
    {
        unsigned char buffer[BLOCK_SIZE];
        int readBytes = fread(buffer, BLOCK_SIZE, 1, corrFile);

        // check if card ended
        if(readBytes != 1)
        {
            fileEnded = 1;
        }

        char filename[8];

        // if(img != NULL)
        // {
        //     fclose(img);
        // }
        printf("to check new jpg\n");

        if(buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            if(newImage = 0 && img != NULL)
            {
                fclose(img);
            }

            newImage = 1;

            printf("new jpg\n");
            // create the file with correct name
            sprintf(filename, "%03i.jpg", recoveredJPG);
            // add 1 to jpg counter
            recoveredJPG++;

            img = fopen(filename, "w");

            printf("img null?\n");
            fwrite(buffer, BLOCK_SIZE, 1, img);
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
