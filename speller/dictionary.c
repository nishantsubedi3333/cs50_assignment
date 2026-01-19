// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <strings.h>
#include <string.h>
#include <stdio.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

unsigned int word_count = 0;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26 * 26;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Get the hash value for the word
    unsigned int index = hash(word);

    // Traverse the linked list at that index bucket
    node *cursor = table[index];

    while (cursor != NULL)
    {
        // strcasecmp compares two strings, ignoring case
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true; // Word found
        }
        // Move to the next node
        cursor = cursor->next;
    }

    return false; // Word not found
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    unsigned long hash_value = 0;
    int c;

    // Iterate through characters of the word
    for (int i = 0; word[i] != '\0'; i++)
    {
        // Get the lowercase version of the character
        c = tolower(word[i]);

        // hash * 31 + c.
        hash_value = hash_value * 31 + c;
    }

    return hash_value % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Opening the dictionary file
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        return false;
    }

    // Initialize all hash table pointers to NULL
    for (int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }

    // Buffer to store a word read from the file
    char word[LENGTH + 1];

    // Read strings one at a time until EOF
    while (fscanf(file, "%s", word) != EOF)
    {
        // Creating a new node for the word
        node *new_node = malloc(sizeof(node));
        if (new_node == NULL)
        {
            fclose(file);
            return false;
        }

        // Copy word into the new node
        strcpy(new_node->word, word);
        new_node->next = NULL;

        // Hashing the word to get an index
        unsigned int index = hash(word);

        // Inserting node into the hash table
        new_node->next = table[index];
        table[index] = new_node;

        // Increment word count
        word_count++;
    }

    // Close the dictionary file
    fclose(file);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return word_count;
}

void free_list(node *head)
{
    if (head == NULL)
    {
        return;
    }

    // Free the rest of the list first
    free_list(head->next);

    // Free the current node
    free(head);
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // Iterate over the hash table
    for (int i = 0; i < N; i++)
    {
        // Free the linked list at the current bucket index
        free_list(table[i]);
    }

    // Reset word count
    word_count = 0;

    return true;
}
