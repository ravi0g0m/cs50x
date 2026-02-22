// program to implement substitution as specified in pset2

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// prototypes
string get_key(int argc, string argv[]);
string substitute(string key, string plain_text);
string print_invalid();
bool alpha_only_string(string s);
bool char_unique_string(string s);
string string_toupper(string s);

/////////////////////////////////
int main(int argc, string argv[])
{
    // get the key
    string key = get_key(argc, argv);
    // get the plaintext
    if (strcmp(key, "invalid") == 0)
    {
        return 1;
    }
    else
    {
        string plain_text = get_string("plaintext:\n");
        // encrypt the plaintext using the key
        string cipher_text = substitute(key, plain_text);
        // print the ciphertext
        printf("ciphertext:\n%s\n", cipher_text);
    }
}

///////////////////////////////////////
// In addition to geting the key from command line argument check the validity of the key.
// key should exist. one and only one command line arguement.
// key should not contain non-alphabetical characters.
// key should be 26 character long.
// every alphabet should only applear once in the key.
// key should be case insensitive.(conver all to upper case)
string get_key(int argc, string argv[])
{
    if (argc != 2 || strlen(argv[1]) != 26)
    {
        return print_invalid();
    }
    else if (alpha_only_string(argv[1]) == false) // check if key contains alphabet only.
    {
        return print_invalid();
    }
    else
    {
        string s = string_toupper(argv[1]);
        if (char_unique_string(s) == false) // check all alphabets are unique in the string.
        {
            return print_invalid();
        }
        else
        {
            return s;
        }
    }
}

////////////////////////////////////////////////
string substitute(string key, string plain_text)
{
    int lenght = strlen(plain_text);
    string cipher_text = NULL;
    cipher_text = malloc(sizeof(cipher_text) * lenght);
    cipher_text = strcpy(cipher_text, plain_text);
    for (int i = 0, l = lenght; i < l; i++)
    {
        char character = plain_text[i];
        if (isalpha(character)) // potential problem: how will if-statment react if the output of
                                // isalpha() is nither 0 nor 1 ?
        {
            int reduced_ascii = 0;
            if (isupper(character))
            {
                reduced_ascii = character - 'A';
                cipher_text[i] = toupper(key[reduced_ascii]);
            }
            else if (islower(character))
            {
                reduced_ascii = character - 'a';
                cipher_text[i] = tolower(key[reduced_ascii]);
            }
        }
        else
        {
            cipher_text[i] = plain_text[i];
        }
    }

    return cipher_text;
}

//////////////////////
string print_invalid()
{
    printf("Usage: ./substitution key\n");
    return "invalid";
}

////////////////////////////////
bool alpha_only_string(string s)
{
    for (int i = 0, l = strlen(s); i < l; i++)
    {
        if (isalpha(s[i]) == 0)
        {
            return false;
        }
    }
    return true;
}

///////////////////////////////
bool char_unique_string(string s)
{
    for (int i = 0, l = strlen(s); i < l; i++)
    {
        for (int j = i + 1; j < l; j++)
        {
            if (s[i] == s[j])
            {
                return false;
            }
        }
    }
    return true;
}

///////////////////////////////
string string_toupper(string s)
{
    for (int i = 0, l = strlen(s); i < l; i++)
    {
        s[i] = toupper(s[i]);
    }
    return s;
}
