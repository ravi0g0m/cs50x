// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// prototypes
void copy_header(FILE *input, FILE *output);
void increase_volume_by_factor(FILE *input, FILE *output, float factor);

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    // TODO: Copy header from input file to output file
    copy_header(input, output);

    // TODO: Read samples from input file and write updated data to output file
    increase_volume_by_factor(input, output, factor);

    // Close files
    fclose(input);
    fclose(output);
}

///////////////////////////////////////////
// first 44-bytes makes the header of a WAV file.
void copy_header(FILE *input, FILE *output)
{
    BYTE b[HEADER_SIZE];
    fread(b, HEADER_SIZE, 1, input);
    fwrite(b, HEADER_SIZE, 1, output);
    return;
}

///////////////////////////////////////////////////////////////////////
// every sample size is 2-byte long.
void increase_volume_by_factor(FILE *input, FILE *output, float factor)
{
    int16_t chunk;
    while (fread(&chunk, sizeof(chunk), 1, input))
    {

        chunk *= factor;
        fwrite(&chunk, sizeof(chunk), 1, output);
    }

    return;
}
