#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int rotX(char)

int main(int argc, string argv[])
{
    // retrieve argument from terminal
    string arg = argv[1];

    // cycle through it to check if it is a number

    for (int i = 0, a = strlen(arg); i < a; i++ )
    {
        if(isalpha(arg[i]) || ispunct(arg[i]))
        {
            printf("Usage: insert positive key cipher \n");
            return 1;
        }
    }

    // use it as key and convert to integer
    int key = atoi(arg);

    // check positivity
    if (key <= 0)
    {
        printf("Usage: insert positive key cipher \n");
        return 1;
    }

    // ask for plaintext
    string plaint = get_string("plaintext: ");

    // loop a letter - check if upper or lower -
    char char1 = plaint[0];
    char expchar = 0;
    if (isupper(char1))
    {
        char1 = (char1 - 65 + key) % 26;
        expchar = char1 + 65;
    }
    // print ciphertext
    printf("key = %i \n", key);
    printf("cipher = %c \n", expchar);
}

char rotX(char c, int k)
{
    if (isupper(c))
    {
        c = (c - 65 + k) % 26;
        return c + 65;
    }
}
