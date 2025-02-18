#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    string text = get_string("Text: ");

    int letters = 0;
    int words = 1;
    int sentences = 0;

    // loop inside text to define words and sentences
    // words are spaces plus 1
    // sentences are every . ! ?
    for (int i = 0, t = strlen(text); i < t; i++)
    {
        if (isalpha(text[i]))
        {
            letters++;
        }
        else if (isspace(text[i]))
        {
            words++;
        }
        else if (text[i] == 46 || text[i] == 33 || text[i] == 63)
        {
            sentences++;
        }
    }

    // L average n letters per 100 words
    float L = (float) letters / (float) words * 100;
    // S average sentences per 100 words
    float S = (float) sentences / (float) words * 100;
    // round up level

    // printf("L: %f \nS: %f \n", L, S);

    float index = 0.0588 * L - 0.296 * S - 15.8;
    index = round(index);

    // printf("index: %f \n", index);

    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %.0f\n", index);
    }

    // printf("l: %i \nw: %i \ns: %i\n", letters, words, sentences);
}
