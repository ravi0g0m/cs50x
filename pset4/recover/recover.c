#include <cs50.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// JPEG_signature: ffd8ffe
const uint8_t JPEG_SIGNATURE[] = {0xff, 0xd8, 0xff, 0xe0};

const int FAT_BLOCK = 512;

// prototypes
bool signature_check(uint8_t buffer[FAT_BLOCK]);

int main(int argc, char *argv[])
{
    // check that the user inputs only one argument.
    if (argc != 2)
    {
        printf("Usage: ./recover file_name");
        return 1;
    }

    char *file_name = argv[1];

    FILE *input = fopen(file_name, "r");
    // check if the file can be opened.
    if (input == NULL)
    {
        printf("Could not open file %s.\n", file_name);
        return 1;
    }

    // read 512 bytes in a loop. repeat as long as the count is less than 50
    // compare the first 4 bypte with the jpeg signature
    // if it is a match close old file. open new file for writing. increment count.
    // else write 512 bytes to already opend file.

    char output[8];
    sprintf(output, "bin.jpg");
    FILE *output_file = fopen(output, "w");
    int count = 0;
    uint8_t buffer[FAT_BLOCK];
    while (fread(buffer, FAT_BLOCK, 1, input))
    {
        if (signature_check(buffer))
        {
            fclose(output_file);
            sprintf(output, "%03i.jpg", count);
            output_file = fopen(output, "w");
            fwrite(buffer, FAT_BLOCK, 1, output_file);
            count++;
        }
        else
        {
            fwrite(buffer, FAT_BLOCK, 1, output_file);
        }
    }
    fclose(input);
    fclose(output_file);
}

bool signature_check(uint8_t buffer[FAT_BLOCK])
{
    for (int j = 0; j < sizeof(JPEG_SIGNATURE) - 1; j++)
    {
        if (JPEG_SIGNATURE[j] != buffer[j])
        {
            return false;
        }
    }
    if (buffer[3] < JPEG_SIGNATURE[3] || buffer[3] > (JPEG_SIGNATURE[3] + 0xf))
    {
        return false;
    }
    return true;
}
