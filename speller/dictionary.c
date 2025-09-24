// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 676;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    int i = hash(word);

    node *cursor = table[i];

    // loop through linked list
    while (cursor != NULL)
    {
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
        else
        {
            cursor = cursor->next;
        }

    }

    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int first_letter = toupper(word[0]) - 'A';
    int second_letter = 0;

    if (word[1] != '\0')
    {
        second_letter = toupper(word[1]) - 'A';
    }

    return 26 * first_letter + second_letter;
}

int wordCount = 0;

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open the dictionary file
    FILE *source = fopen(dictionary, "r");
    if (source == NULL)
    {
        return false;
    }

    char word[LENGTH+1];

    // Read each word in the file
    while(fscanf(source, "%s", word) != EOF)
    {
        // Add each word to the hash table
        if (table[hash(word)] == NULL)
        {
            node *n = malloc(sizeof(node));
            strcpy(n->word, word);
            n->next = NULL;
            table[hash(word)] = n;
            wordCount++;
        }
        else
        {
            node *n = malloc(sizeof(node));
            strcpy(n->word, word);
            n->next = table[hash(word)];
            table[hash(word)] = n;
            wordCount++;
        }
    }

    // Close the dictionary file
    fclose(source);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    if (wordCount > 0)
    {
        return wordCount;
    }
    else
    {
        return 0;
    }
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for(int i = 0; i < N; i++)
    {
        node *cursor = table[i];

        // loop through linked list
        while (cursor != NULL)
        {
            node *tmp = cursor;

            cursor = tmp->next;

            free(tmp);
        }
    }

    return true;
}
