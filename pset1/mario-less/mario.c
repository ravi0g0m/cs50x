#include <cs50.h>
#include <stdio.h>

int main(void)
{

    int height = get_int("Height: ");
    while (height <= 0)
    {
        printf("Please intpu an integer greater than zero \n");
        height = get_int("Height: ");
    }

    // This loop jumps from one line to next untill the specified hight is reached.
    for (int i = 0; i < height; i++)
    {
        // This loop prints spaces in a line before the hashes start to align the pyramid right.
        for (int j = 0; j < height - 1 - i; j++)
        {
            printf(" ");
        }

        // This loop prints the hashes in a line after the spaces
        for (int j = 0; j < i + 1; j++)
        {
            printf("#");
        }
        // jump to next line.
        printf("\n");
    }
}
