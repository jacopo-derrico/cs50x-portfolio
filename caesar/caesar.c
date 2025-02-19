#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, string argv[])
{
    // retrieve argument from terminal
    // cycle through it to check if it is a number
    // use it as key
    string arg = argv[1];

    for (int i = 0, a = strlen(arg); i < a; i++ )
    {
        if(isalpha(arg[i]) || ispunct(arg[i]))
        {
            printf("Usage: insert positive key cipher \n");
            return 1;
        }
    }
    int key = atoi(arg);

    if (key <= 0)
    {
        printf("Usage: insert positive key cipher \n");
        return 1;
    }

    // ask for plaintext
    string plaint = get_string("plaintext: ");
    // print ciphertext
    printf("key = %i \n", key);
}
