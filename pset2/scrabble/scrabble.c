#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// create an array of points in the order of the alphabets
const int POINTS[26] = {1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,
                        1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

////////////////////
int main(void)
{
    // verify by printing the points next to alphabets.
    /*for(int i = 0; i < 26; i++)
    {
        printf("%c: %i \n", 65 + i, POINTS[i]);
    }*/

    // get user input
    string word[2];
    for (int i = 0; i < 2; i++)
    {
        word[i] = get_string("Player %i: ", i + 1);
    }

    // convert all the alphabets to upper case
    for (int i = 0; i < 2; i++)
    {
        int length = strlen(word[i]);
        for (int j = 0; j < length; j++)
        {
            word[i][j] = toupper(word[i][j]);
        }
        // printf("%s\n",word[i]);
    }

    // score the words
    int score[2] = {0, 0};
    for (int i = 0; i < 2; i++)
    {
        int length = strlen(word[i]);
        for (int j = 0; j < length; j++)
        {
            int lowerbound = 'A';
            int upperbound = 'Z';
            int letter = word[i][j];
            if (letter >= lowerbound && letter <= upperbound)
            {
                score[i] += POINTS[letter - lowerbound];
            }
        }
    }

    // determine and print the winner
    if (score[0] > score[1])
    {
        printf("Player 1 wins!\n");
    }
    else if (score[0] < score[1])
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}
