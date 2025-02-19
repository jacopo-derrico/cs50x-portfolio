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
    // int key = atoi(argv[1]);
    string arg = argv[1];

    for (i = 0, a = strlen(arg);  )

    if (isalpha(argv[1]) || argv[1] < 1)
    {
        printf("Usage: insert positive key cipher \n");
        return 1;
    }
    // ask for plaintext
    string plaint = get_string("plaintext: ");
    // print ciphertext
    printf("key = %i", key);
}
