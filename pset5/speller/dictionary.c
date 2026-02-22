// Implements a dictionary's functionality

#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// number of characters the hash will depend on.
const unsigned int hash_length = 4;

// TODO: Choose number of buckets in hash table
const unsigned int N = (27 * 27 * 27 * 27); // 26 + 1 the extra space in the array is for the words
                                            // which have lenght less than hash_lenght.

// Hash table
node *table[N];

// prototypes
unsigned int hash(const char *word);
void initilise_hash_table();
bool place_in_hash_table(node *complete_node);
void free_linked_list(node *link);
void print_dictionary();

/////////////////////////////
// Returns true if word is in dictionary, else false
bool check(const char *word)
{

    char low_word[strlen(word) + 1];
    for (int i = 0, l = strlen(word) + 1; i < l; i++)
    {
        low_word[i] = tolower(word[i]);
    }

    // TODO
    int hash_value = hash(low_word);

    node *next = table[hash_value];
    while (next != NULL)
    {
        if (strcmp(next->word, low_word) == 0)
        {
            return true;
        }
        else
        {
            next = next->next;
        }
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int hash_value = 0;
    // use the first two charachters of the word to generate a hash function.
    // when hash_lenght is 2 the power of 26 in the first interation of the loop should be 1
    for (int i = 0; i < hash_length; i++)
    {
        if (isalpha(word[i]) != 0)
        {
            hash_value += pow(27, ((hash_length - 1) - i)) * (toupper(word[i]) - 'A');
        }
        else if (word[i] == '\0')
        {
            break;
        }
    }

    // ßprintf("hash value: %i\n",hash_value);
    return hash_value;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    // initilise hash table
    // open file.
    // Iterate though each word in the file. every word ends with '\n' characher
    // Generate hash for each word
    // place a link to the node of the word in the hash table according to the generated hash.
    // if a link to the node already exists, follow the node chain and the place the link to the
    // current node in the next variable of the last node.

    initilise_hash_table();
    // printf("load function is being executed\n");
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        printf("could not open dictionary file\n");
        return false;
    }

    int count = 0;
    char word[LENGTH + 1];
    while (fread(&word[count], sizeof(char), 1, file) != 0)
    {
        if (word[count] == '\n')
        {
            word[count] = '\0';
            count = 0;
            // printf("word: %s\n", word);
            node *complete_node = malloc(sizeof(node));
            // may need to place a null character at the end of the string. solved 3 lines before.
            strcpy(complete_node->word, word);
            complete_node->next = NULL;
            if (!place_in_hash_table(complete_node))
            {
                printf("Node could not be placed\n");
                // printf("%s\n",complete_node -> word);
                return false;
            }
        }
        else
        {
            count++;
        }
    }

    // print_dictionary();
    fclose(file);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    int count = 0;
    for (int i = 0; i < N; i++)
    {
        if (table[i] != NULL)
        {
            count++;
            node *next = table[i]->next;
            while (next != NULL)
            {
                next = next->next;
                count++;
            }
        }
    }
    return count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    for (int i = 0; i < N; i++)
    {
        free_linked_list(table[i]);
    }
    return true;
}

///////////////////////////
// set all the pointers in the table array to null
// each element of this array is a pointr to a node and it should point to nowhere unless an node
// has been added.
void initilise_hash_table()
{
    for (int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }
}

bool place_in_hash_table(node *complete_node)
{
    // place the node in the has table
    int hash_value = hash(complete_node->word);
    // if the hash table at hash_value is null place it there.
    if (table[hash_value] == NULL)
    {
        table[hash_value] = complete_node;
        return true;
    }
    // else follow the node to the end of the linked list and place it there.
    else
    {
        node *current = table[hash_value];
        while (current->next != NULL)
        {
            current = current->next;
        }
        current->next = complete_node;
        return true;
    }
    return false;
}

///////////////////////
void free_linked_list(node *link)
{
    if (link == NULL)
    {
        return;
    }
    else
    {
        free_linked_list(link->next);
        free(link);
    }
}

/////////////////////////
void print_dictionary()
{
    for (int i = 0; i < N; i++)
    {
        node *next = table[i];
        while (next != NULL)
        {
            printf("%s\n", next->word);
            next = next->next;
        }
    }
}
