// pset2: implementation of caesar cipher algorithm

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{
    // check if the user provided exactly one argument
    if (argc != 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
    else
    {
        string argument = argv[1];
        // check if the user provided numbrical characters as agrument
        for (int i = 0, l = strlen(argument); i < l; i++)
        {
            if (isdigit(argument[i]) == 0)
            {
                printf("Usage: ./caesar key\n");
                return 1;
            }
        }
        int key = atoi(argument);
        // if there is no other symbols in the argument other than decimal digits, they user would
        // have entered a positive integerl. Hence no need to check if the number is positive.

        string plain_text = get_string("plaintext:  ");
        string cipher_text = plain_text;

        for (int i = 0, l = strlen(plain_text); i < l; i++)
        {
            char character = plain_text[i];
            if (isalpha(character))
            {
                char first_character = 'a';
                if (isupper(character))
                {
                    first_character = 'A';
                }
                int pi = character - first_character;
                int ci = (pi + key) % 26;
                cipher_text[i] = (char) (ci + first_character);
            }
        }
        printf("ciphertext: %s\n", cipher_text);
    }
}
