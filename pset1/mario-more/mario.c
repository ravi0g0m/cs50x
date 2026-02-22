#include <cs50.h>
#include <stdio.h>

// prototypes
void print_hashes(int i);

//////////////
int main(void)
{
    printf("Please provide a number between 1 and 8 including 1 and 8.\n");
    int height = get_int("Height: ");

    // force the user to give a integer with in the limit [1,8]
    while (height < 1 || height > 8)
    {
        printf("Please provide a number between 1 and 8 including 1 and 8.\n");
        height = get_int("Height: ");
    }

    // jump from one line to the next
    for (int i = 0; i < height; i++)
    {
        // print the spaces at the start of a line to make the first pyramid right aligned
        for (int j = 0; j < height - i - 1; j++)
        {
            printf(" ");
        }

        // in the current line, print hashes of the first pyramid
        print_hashes(i + 1);

        // print 2 spaces between the two pyramids
        printf("  ");

        // in the current line, print the hashes of the second pyramid
        print_hashes(i + 1);

        // jump to next line
        printf("\n");
    }
}

void print_hashes(int i)
{
    for (int j = 0; j < i; j++)
    {
        printf("#");
    }
}
