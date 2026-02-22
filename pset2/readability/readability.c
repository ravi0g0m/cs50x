#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// prototypes
int count_letters(string text);
int count_words(string text);
int count_sentences(string text);

// specfication
// index = 0.0588 * L - 0.296 * S - 15.8
// L is the average number of letters per 100 words in the text
// S is the average number of sentences per 100 words in the text

//////////////
int main(void)
{
    // get the block of text from the user.
    string text = get_string("Text: ");
    int number_of_letters = count_letters(text);
    int number_of_words = count_words(text);
    int number_of_sentences = count_sentences(text);

    float L = (number_of_letters / (float) number_of_words) * 100;
    float S = (number_of_sentences / (float) number_of_words) * 100;

    float index = 0.0588 * L - 0.296 * S - 15.8;
    int rounded_index = round(index);

    // printf("Index : %.3f\n", index);
    if (rounded_index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (rounded_index > 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", rounded_index);
    }
}

//////////////////////////////////
// count only if the character is in the range of ascii vaules of uppercase alphabets
int count_letters(string text)
{
    int number_of_letters = 0;
    int text_length = strlen(text);
    for (int i = 0; i < text_length; i++)
    {
        int letter = toupper(text[i]);
        if (letter >= (int) 'A' && letter <= (int) 'Z')
        {
            number_of_letters++;
        }
    }
    return number_of_letters;
}

/////////////////////////////
// count the number of spaces and add one in the end.
int count_words(string text)
{
    int number_of_words = 0;
    int text_length = strlen(text);
    int space = ' ';
    for (int i = 0; i < text_length; i++)
    {
        int letter = text[i];
        if (letter == space)
        {
            number_of_words++;
        }
    }
    return number_of_words + 1;
}

////////////////////////////////////
// count the number of full stops
int count_sentences(string text)
{
    int number_of_sentences = 0;
    int text_length = strlen(text);
    int full_stop = '.';
    int question_mark = '?';
    int exclamation_mark = '!';
    for (int i = 0; i < text_length; i++)
    {
        int letter = text[i];
        if (letter == full_stop || letter == question_mark || letter == exclamation_mark)
        {
            number_of_sentences++;
        }
    }
    return number_of_sentences;
}
