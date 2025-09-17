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

    int fileEnded = 0;
    FILE *img = NULL;

    // count how many jpg found till now
    int recoveredJPG = 0;

    while(!fileEnded)
    {
        unsigned char buffer[BLOCK_SIZE];
        int readBytes = fread(buffer, 1, BLOCK_SIZE, corrFile);
        printf("%i\n", readBytes);
        // check if card ended
        if(readBytes < 512  && readBytes > 0)
        {
            printf("%i\n", readBytes);
            //  write bytes remaining to last image
            if(img != NULL)
            {
                fwrite(buffer, 1, readBytes, img);
            }
            fclose(img);
            fileEnded = 1;
        } else if(readBytes == 0)
        {
            printf("closing");
            if(img != NULL)
            {
                fclose(img);
            }
            fileEnded = 1;
        }

        char filename[8];

        if(readBytes == BLOCK_SIZE)
        {
            if(buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
            {
                if(img != NULL)
                {
                    fclose(img);
                }

                // create the file with correct name
                sprintf(filename, "%03i.jpg", recoveredJPG);
                // add 1 to jpg counter
                recoveredJPG++;

                if(img != NULL)
                {
                    img = fopen(filename, "w");
                    fwrite(buffer, BLOCK_SIZE, 1, img);
                }


            } else if(img != NULL)
            {
                fwrite(buffer, BLOCK_SIZE, 1, img);
            }
        }
    }
    // close ramaining files
    fclose(corrFile);
}
