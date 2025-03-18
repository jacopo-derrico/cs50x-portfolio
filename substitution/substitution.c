#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char subsX(char c, string k);
char checkDouble(char c, int index, string k);

int main(int argc, string argv[])
{
    // declaration of useful variables
    string key;
    int keylen = 26;

    // check if there is an input
    if (argc == 2 && strlen(argv[1]) == keylen)
    {
        // retrieve argument from terminal
        key = argv[1];
        // cycle through it to check if it is only alpha char and if has double
        for (int i = 0; i < keylen; i++)
        {
            if (isdigit(key[i]) || ispunct(key[i]))
            {
                printf("Usage: insert 26-character key \n");
                return 1;
            }
            if (checkDouble(key[i], i, key) == 1)
            {
                printf("Usage: insert 26-character key \n");
                return 1;
            }
        }
    }
    else
    {
        printf("Usage: insert 26-character key \n");
        return 1;
    }

    // ask for plaintext
    string plaint = get_string("plaintext: ");

    // loop letters to substitute
    for (int i = 0, pt = strlen(plaint); i < pt; i++)
    {
        plaint[i] = subsX(plaint[i], key);
    }
    // print ciphertext
    printf("ciphertext: %s\n", plaint);
}

// function to substitute character
char subsX(char c, string k)
{
    int upperA = 65; // ASCII 'A' position
    int lowerA = 97; // ASCII 'a' position
    int diff = 32;   // ASCII 'A' to 'a' difference

    if (isupper(c))
    {
        if (isupper(k[c - upperA]))
        {
            c = k[c - upperA];
        }
        else
        {
            c = k[c - upperA] - diff;
        }
        return c;
    }
    else if (islower(c))
    {
        if (islower(k[c - lowerA]))
        {
            c = k[c - lowerA];
        }
        else
        {
            c = k[c - lowerA] + diff;
        }
        return c;
    }
    return c;
}

// function to check character doubles in a string
char checkDouble(char c, int index, string k)
{
    c = toupper(c);
    int starting = index + 1;

    for (int i = starting; i < strlen(k); i++)
    {
        if (c == toupper(k[i]))
        {
            return 1;
        }
    }
    return 0;
}
