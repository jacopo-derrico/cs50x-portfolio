#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char rotX(char c, int k);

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
    for (int i = 0, pt = strlen(plaint); i < pt; i++)
    {
        plaint[i] = rotX(plaint[i], key);
    }
    // print ciphertext
    printf("key = %i \n", key);
    printf("cipher = %s \n", plaint);
}

char rotX(char c, int k)
{
    if (isupper(c))
    {
        c = (c - 65 + k) % 26;
        return c + 65;
    }
    else if (islower(c))
    {
        c = (c - 97 + k) % 26;
        return c + 97;
    }
    return
}
